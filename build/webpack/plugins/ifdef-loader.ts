// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

/* This file incorporates work from the ifdef-loader project covered by the
 * MIT license:
 * https://github.com/nippur72/ifdef-loader/commit/7382b6d36842781a0b5a691e09d9af4cfe9df30f
 */

import loaderUtils from 'loader-utils'

interface OptionObject {
  [key: string]: any
}

interface Range {
  from: number
  to: number
}

/** Holds the line indexes for a complete #if block */
class IfBlock {
  lineIf: number
  lineEndIf: number
  elifs: number[]
  lineElse: number | null
  innerIfs: IfBlock[]

  /**
   * @param line_if Line index of #if
   * @param line_endif Line index of #endif
   * @param elifs Line indexes of #elifs
   * @param line_else Line index of #else, or null
   * @param inner_ifs List of any IfBlocks that are contained within this IfBlock
   */
  constructor(
    lineIf: number,
    lineEndIf: number,
    elifs: number[] = [],
    lineElse: number | null = null,
    innerIfs: IfBlock[] = [],
  ) {
    this.lineIf = lineIf
    this.lineEndIf = lineEndIf
    this.elifs = elifs
    this.lineElse = lineElse
    this.innerIfs = innerIfs
  }

  getIfRange(): Range {
    const to =
      this.elifs.length > 0
        ? this.elifs[0]!
        : this.lineElse != null
          ? this.lineElse
          : this.lineEndIf
    return { from: this.lineIf, to }
  }

  getElifRange(index: number): Range {
    if (this.elifs.length > index) {
      const from = this.elifs[index]!
      const to =
        this.elifs.length > index + 1
          ? this.elifs[index + 1]!
          : this.lineElse != null
            ? this.lineElse
            : this.lineEndIf
      return { from, to }
    } else {
      throw new Error(
        `Invalid elif index '${index}', there are only ${this.elifs.length} elifs`,
      )
    }
  }

  getElseRange(): Range {
    if (this.lineElse != null) {
      return { from: this.lineElse, to: this.lineEndIf }
    } else {
      throw new Error('Cannot use elseRange when elseIx is null')
    }
  }
}

const IfType = { If: 1, Elif: 2 } as const

export function parse(source: string, defs: OptionObject): string {
  // early skip check: do not process file when no 'if expr="..."' are contained
  if (!source.includes('\u003Cif expr="')) return source

  const lines = source.split(/\r\n|\n|\r/)

  const ifBlocks = findIfBlocks(lines)
  for (let ifBlock of ifBlocks) {
    applyIf(lines, ifBlock, defs)
  }

  return lines.join('\n')
}

function findIfBlocks(lines: string[]): IfBlock[] {
  const blocks: IfBlock[] = []
  for (let i = 0; i < lines.length; i++) {
    if (matchIf(lines[i]!)) {
      const ifBlock = parseIfBlock(lines, i)
      blocks.push(ifBlock)
      i = ifBlock.lineEndIf
    }
  }
  return blocks
}

/**
 * Parse #if statement at given locatoin
 * @param ifBlockStart Line on which the '#if' is located. (Given line MUST be start of an if-block)
 */
function parseIfBlock(lines: string[], ifBlockStart: number): IfBlock {
  let foundElifs: number[] = []
  let foundElse: number | null = null
  let foundEnd: number | undefined
  let innerIfs: IfBlock[] = []

  for (let i = ifBlockStart + 1; i < lines.length; i++) {
    const curLine = lines[i]!

    const innerIfMatch = matchIf(curLine)
    if (innerIfMatch) {
      const innerIf = parseIfBlock(lines, i)
      innerIfs.push(innerIf)
      i = innerIf.lineEndIf
      continue
    }

    const elifMatch = matchIf(curLine, IfType.Elif)
    if (elifMatch) {
      foundElifs.push(i)
      continue
    }

    const elseMatch = matchElse(curLine)
    if (elseMatch) {
      foundElse = i
      continue
    }

    const endMatch = matchEndif(curLine)
    if (endMatch) {
      foundEnd = i
      break
    }
  }

  if (foundEnd === undefined) {
    throw new Error(`#if without #endif on line ${ifBlockStart + 1}`)
  }
  return new IfBlock(ifBlockStart, foundEnd, foundElifs, foundElse, innerIfs)
}

const ifRegex = () => /\/\/ \<(if|elif) expr="(.*)"\>$/g

function matchIf(
  line: string,
  type: (typeof IfType)[keyof typeof IfType] = IfType.If,
): boolean {
  const re = ifRegex()
  const match = re.exec(line)
  return (
    match !== null
    && ((type === IfType.If && match[1] === 'if')
      || (type === IfType.Elif && match[1] === 'elif'))
  )
}

/**
 * @param line Line to parse, must be a valid \u003Cif expr="..."> statement
 * @returns The if condition
 */
function parseIf(line: string): string {
  const re = ifRegex()
  const match = re.exec(line)
  if (match && match[2]) {
    return match[2].trim()
  } else {
    throw new Error(`Could not parse \u003Cif expr="...">: '${line}'`)
  }
}

function matchEndif(line: string): boolean {
  const re = /\/\/ <\/if>/g
  const match = re.exec(line)
  return Boolean(match)
}

function matchElse(line: string): boolean {
  const re = /\/\/ <else>/g
  const match = re.exec(line)
  return Boolean(match)
}

/** Includes and excludes relevant lines based on evaluation of the provided IfBlock */
function applyIf(lines: string[], ifBlock: IfBlock, defs: OptionObject) {
  let includeRange: Range | null = null

  // gets the condition and parses it
  const ifCond = parseIf(lines[ifBlock.lineIf]!)
  const ifRes = evaluate(ifCond, defs)

  // finds which part of the #if has to be included, all else is excluded

  if (ifRes) {
    // include the #if body
    includeRange = ifBlock.getIfRange()
  } else {
    // if there are #elif checks if one has to be included
    for (let elifIx = 0; elifIx < ifBlock.elifs.length; elifIx++) {
      const elifLine = lines[ifBlock.elifs[elifIx]!]!
      const elifCond = parseIf(elifLine)
      const elifRes = evaluate(elifCond, defs)
      if (elifRes) {
        // include #elif
        includeRange = ifBlock.getElifRange(elifIx)
        break
      }
    }

    // if no #elif are found then goes to #else branch
    if (includeRange === null) {
      if (ifBlock.lineElse != null) {
        includeRange = ifBlock.getElseRange()
      }
    }
  }

  // blanks everything except the part that has to be included
  if (includeRange !== null) {
    blankCode(lines, ifBlock.lineIf, includeRange.from) // blanks: \u003Cif expr="..."> ... "from"
    blankCode(lines, includeRange.to, ifBlock.lineEndIf) // blanks: "to" ... </if>
  } else {
    blankCode(lines, ifBlock.lineIf, ifBlock.lineEndIf) // blanks: \u003Cif expr="..."> ... </if>
  }

  // apply to inner #if blocks that have not already been erased
  for (let innerIf of ifBlock.innerIfs) {
    if (
      includeRange != null
      && innerIf.lineIf >= includeRange.from
      && innerIf.lineIf <= includeRange.to
    ) {
      applyIf(lines, innerIf, defs)
    }
  }
}

type Token =
  | { kind: 'ident'; value: string }
  | { kind: 'string'; value: string }
  | { kind: 'number'; value: number }
  | { kind: 'op'; value: string }
  | { kind: 'lparen' }
  | { kind: 'rparen' }

const COMPARISON_OPS = ['===', '!==', '==', '!=', '>=', '<=', '>', '<']

function tokenizeCondition(condition: string): Token[] {
  const tokens: Token[] = []
  let i = 0
  while (i < condition.length) {
    const ch = condition[i]!
    if (ch === ' ' || ch === '\t') {
      i++
    } else if (ch === '(') {
      tokens.push({ kind: 'lparen' })
      i++
    } else if (ch === ')') {
      tokens.push({ kind: 'rparen' })
      i++
    } else if (ch === "'" || ch === '"') {
      let value = ''
      i++
      while (i < condition.length && condition[i] !== ch) {
        if (condition[i] === '\\' && i + 1 < condition.length) {
          i++
        }
        value += condition[i]
        i++
      }
      if (i >= condition.length) {
        throw new Error('unterminated string literal')
      }
      i++
      tokens.push({ kind: 'string', value })
    } else if (/[0-9]/.test(ch)) {
      let text = ''
      while (i < condition.length && /[0-9.]/.test(condition[i]!)) {
        text += condition[i]
        i++
      }
      tokens.push({ kind: 'number', value: Number(text) })
    } else if (/[A-Za-z_$]/.test(ch)) {
      let text = ''
      while (i < condition.length && /[A-Za-z0-9_$]/.test(condition[i]!)) {
        text += condition[i]
        i++
      }
      tokens.push({ kind: 'ident', value: text })
    } else {
      const op = [
        '===',
        '!==',
        '&&',
        '||',
        '==',
        '!=',
        '>=',
        '<=',
        '>',
        '<',
        '!',
      ].find((candidate) => condition.startsWith(candidate, i))
      if (!op) {
        throw new Error(`unexpected character '${ch}'`)
      }
      tokens.push({ kind: 'op', value: op })
      i += op.length
    }
  }
  return tokens
}

// Recursive-descent evaluator for if-expr conditions. Only identifiers
// (looked up in `defs`), string/number/boolean literals, comparisons,
// `!`/`not`, `&&`/`and`, `||`/`or` and parentheses are supported;
// anything else (calls, property access, assignments) is a syntax
// error. This replaces `new Function(...)`, which executed the
// condition text as code on the build host.
class ConditionEvaluator {
  private pos = 0
  private tokens: Token[]
  private defs: OptionObject

  constructor(tokens: Token[], defs: OptionObject) {
    this.tokens = tokens
    this.defs = defs
  }

  evaluate(): boolean {
    const value = this.parseOr()
    if (this.pos !== this.tokens.length) {
      throw new Error('unexpected trailing tokens')
    }
    return Boolean(value)
  }

  private peek(): Token | undefined {
    return this.tokens[this.pos]
  }

  private isOp(...values: string[]): boolean {
    const token = this.peek()
    return (
      (token?.kind === 'op' && values.includes(token.value))
      || (token?.kind === 'ident' && values.includes(token.value))
    )
  }

  private parseOr(): unknown {
    let value = this.parseAnd()
    while (this.isOp('||', 'or')) {
      this.pos++
      const rhs = this.parseAnd()
      value = Boolean(value) || Boolean(rhs)
    }
    return value
  }

  private parseAnd(): unknown {
    let value = this.parseComparison()
    while (this.isOp('&&', 'and')) {
      this.pos++
      const rhs = this.parseComparison()
      value = Boolean(value) && Boolean(rhs)
    }
    return value
  }

  private parseComparison(): unknown {
    const lhs = this.parseUnary()
    const token = this.peek()
    if (token?.kind !== 'op' || !COMPARISON_OPS.includes(token.value)) {
      return lhs
    }
    this.pos++
    const rhs = this.parseUnary()
    switch (token.value) {
      case '===':
        return lhs === rhs
      case '!==':
        return lhs !== rhs
      case '==':
        return lhs == rhs // eslint-disable-line eqeqeq
      case '!=':
        return lhs != rhs // eslint-disable-line eqeqeq
      case '>=':
        return (lhs as number) >= (rhs as number)
      case '<=':
        return (lhs as number) <= (rhs as number)
      case '>':
        return (lhs as number) > (rhs as number)
      default:
        return (lhs as number) < (rhs as number)
    }
  }

  private parseUnary(): unknown {
    if (this.isOp('!', 'not')) {
      this.pos++
      return !this.parseUnary()
    }
    return this.parsePrimary()
  }

  private parsePrimary(): unknown {
    const token = this.peek()
    if (!token) {
      throw new Error('unexpected end of condition')
    }
    this.pos++
    switch (token.kind) {
      case 'lparen': {
        const value = this.parseOr()
        if (this.peek()?.kind !== 'rparen') {
          throw new Error('missing closing parenthesis')
        }
        this.pos++
        return value
      }
      case 'string':
      case 'number':
        return token.value
      case 'ident': {
        if (token.value === 'true') return true
        if (token.value === 'false') return false
        if (token.value === 'null') return null
        if (token.value === 'undefined') return undefined
        if (!(token.value in this.defs)) {
          throw new Error(`unknown identifier '${token.value}'`)
        }
        return this.defs[token.value]
      }
      default:
        throw new Error('unexpected token')
    }
  }
}


/**
 * @return true if block has to be preserved
 */
function evaluate(condition: string, defs: OptionObject): boolean {
  try {
    return new ConditionEvaluator(
      tokenizeCondition(condition),
      defs,
    ).evaluate()
  } catch (error) {
    throw new Error(
      `error evaluation \u003Cif expr="..."> condition(${condition}): ${error}`,
    )
  }
}

function blankCode(lines: string[], start: number, end: number) {
  for (let t = start; t <= end; t++) {
    const line = lines[t]!
    const len = line.length
    const lastChar = line.charAt(len - 1)
    const windowsTermination = lastChar === '\r'
    lines[t] = windowsTermination ? '\r' : ''
  }
}

export default function (source: string, map) {
  this.cacheable?.()

  const options = loaderUtils.getOptions(this) || {}
  const originalData = options.json || options

  const data = { ...originalData }

  try {
    source = parse(source, data)
    this.callback(null, source, map)
  } catch (err) {
    const errorMessage = `ifdef-loader error: ${err}`
    this.callback(new Error(errorMessage))
  }
}
