# Copyright (c) 2021 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

import codecs
import os.path

from mojom.parse import ast
from mojom.parse import conditional_features
from mojom.parse import parser

# Attribute constant to mark a definition as a new one. If a definition with
# same name already exists, it's an error to add a new one.
_DEFINITION_ADD = 1
# Attribute constant to mark a definition as the one to extend. If a definition
# with same name and type doesn't exist, it's an error to extend one.
_DEFINITION_EXTEND = 2


# Predicate for an import filename.
def _AstImportPred(crux_import, ast_import):
    return crux_import.import_filename == ast_import.import_filename


# Predicate for a definition name (doesn't check type).
def _AstDefinitionNamePred(crux_definition, ast_definition):
    return crux_definition.mojom_name == ast_definition.mojom_name


# Predicate for definition name and type.
def _AstDefinitionPred(crux_definition, ast_definition):
    return _AstDefinitionNamePred(
        crux_definition, ast_definition
    ) and isinstance(crux_definition, type(ast_definition))


# Returns required action from a definition attributes list.
def _GetCruxDefinitionAction(crux_definition):
    if isinstance(crux_definition, ast.Const):
        # Const can only be added.
        return _DEFINITION_ADD

    if crux_definition.attribute_list:
        for attribute in crux_definition.attribute_list:
            if attribute.key.name == 'CruxAdd':
                return _DEFINITION_ADD
            if attribute.key.name == 'CruxExtend':
                return _DEFINITION_EXTEND

    raise ValueError(
        "Definition should have [CruxAdd] or [CruxExtend] attribute: %s"
        % crux_definition.mojom_name
    )


# Validates that a definition with same name doesn't exist in the list.
def _CheckDefinitionDoesntExist(crux_definition, ast_items):
    if any(
        _AstDefinitionNamePred(crux_definition, item) for item in ast_items
    ):
        raise ValueError(
            "Definition already exists: %s" % crux_definition.mojom_name
        )


# Finds a definition by name and type.
def _FindMatchingDefinition(crux_definition, ast_definitions):
    for ast_definition in ast_definitions:
        if _AstDefinitionPred(crux_definition, ast_definition):
            return ast_definition

    return None


# Adds new items to an existing mojom definition.
def _ExtendAstDefinition(crux_definition, ast_definition):
    if isinstance(crux_definition, ast.Enum):
        for item in crux_definition.enum_value_list:
            _CheckDefinitionDoesntExist(item, ast_definition.enum_value_list)
            ast_definition.enum_value_list.Append(item)
    elif isinstance(crux_definition, (ast.Interface, ast.Struct, ast.Union)):
        items_to_append = []
        for item in reversed(crux_definition.body.items):
            if isinstance(item, (ast.Const, ast.Enum)):
                # Handle nested types.
                _ApplyCruxDefinition(item, ast_definition.body)
            else:
                _CheckDefinitionDoesntExist(item, ast_definition.body)
                items_to_append.append(item)
        # Restore members order and append them as declared.
        for item in reversed(items_to_append):
            ast_definition.body.Append(item)
    else:
        raise ValueError(
            "Unhandled definition: %s" % crux_definition.mojom_name
        )


# Adds or extends mojom ast definition.
def _ApplyCruxDefinition(crux_definition, ast_definitions):
    definition_action = _GetCruxDefinitionAction(crux_definition)
    if definition_action == _DEFINITION_ADD:
        _CheckDefinitionDoesntExist(crux_definition, ast_definitions)
        if isinstance(ast_definitions, ast.NodeListBase):
            ast_definitions.Insert(crux_definition)
        else:
            ast_definitions.insert(0, crux_definition)
    elif definition_action == _DEFINITION_EXTEND:
        ast_definition_to_extend = _FindMatchingDefinition(
            crux_definition, ast_definitions
        )
        if not ast_definition_to_extend:
            raise ValueError(
                "Trying to extend non-existent definition: %s"
                % crux_definition.mojom_name
            )
        _ExtendAstDefinition(crux_definition, ast_definition_to_extend)
    else:
        raise ValueError(
            "Unknown definition action requested: %s"
            % crux_definition.mojom_name
        )


# Applies changes to original mojom ast using crux ast.
def _ApplyCruxAstChanges(crux_ast, parsed_ast):
    # Make sure the module name is correct.
    if crux_ast.module != parsed_ast.module:
        raise ValueError(
            f"Mojo module ids are not equal while trying to patch: "
            f"{crux_ast.module.mojom_namespace} vs "
            f"{parsed_ast.module.mojom_namespace}. "
            "(Maybe missing an attribute?)"
        )

    # Add new imports.
    for crux_import in crux_ast.import_list:
        if not any(
            _AstImportPred(crux_import, imp) for imp in parsed_ast.import_list
        ):
            parsed_ast.import_list.Append(crux_import)

    # Add/extend mojo definitions and keep the type dependency order valid.
    #
    # At a later stage a mojo generator expects all types to be in order of use.
    # To acknowledge this we insert all new definitions in reversed order at
    # 0-position which will effectively place them in the right order as it was
    # declared in chromium_src/**/*.mojom *before* all existing definitions in
    # the original mojom.
    #
    # Enum values, struct/union members, interface methods are always appended.
    for crux_definition in reversed(crux_ast.definition_list):
        _ApplyCruxDefinition(crux_definition, parsed_ast.definition_list)


# Search for mojom file in 'chromium_src' and apply AST changes.
#
# Can add imports, enums, interfaces, structs, unions. Can extend enum values,
# interface members, struct fields, union members.
#
# To be more strict with patching, attributes [CruxAdd] or [CruxExtend] should
# be used.
def _PatchInCruxMojomAst(mojom_abspath, parsed_ast, enabled_features):
    # Get this script absolute location.
    this_py_path = os.path.realpath(__file__)

    # Get the original chromium dir location.
    chromium_original_dir = os.path.abspath(
        os.path.join(this_py_path, *[os.pardir] * 5)
    )

    if len(chromium_original_dir) >= len(mojom_abspath) + 1:
        raise RuntimeError("Could not get original chromium src dir")

    # Build crux/chromium_src path.
    chromium_src_abspath = os.path.join(
        chromium_original_dir, 'crux', 'chromium_src'
    )
    if not os.path.isdir(chromium_src_abspath):
        raise RuntimeError(
            "Could not find crux/chromium_src. %s is not a dir"
            % chromium_src_abspath
        )

    # Relative path.
    mojom_relpath = mojom_abspath[len(chromium_original_dir) + 1 :]

    # Build possible crux/chromium_src/**/*.mojom path.
    crux_mojom_abspath = os.path.join(chromium_src_abspath, mojom_relpath)
    if not os.path.isfile(crux_mojom_abspath):
        # Nothing to patch.
        return

    # Open and parse crux/chromium_src/**/*.mojom file.
    with codecs.open(crux_mojom_abspath, encoding='utf-8') as f:
        crux_ast = parser.Parse(f.read(), crux_mojom_abspath)
        conditional_features.RemoveDisabledDefinitions(
            crux_ast, enabled_features
        )

        _ApplyCruxAstChanges(crux_ast, parsed_ast)


# Can't use @override_utils, because mojom_parser is running via multiprocessing
# which can't restore local variables required for @override_utils to work.
assert '_ParseAstHelper' in globals()
# pylint: disable-next=used-before-assignment
orig_parse_ast_helper = _ParseAstHelper


def _ParseAstHelper(mojom_abspath, mojom_path, enabled_features):
    mojom_abspath, parsed_ast = orig_parse_ast_helper(
        mojom_abspath, mojom_path, enabled_features
    )
    _PatchInCruxMojomAst(mojom_abspath, parsed_ast, enabled_features)
    return mojom_abspath, parsed_ast
