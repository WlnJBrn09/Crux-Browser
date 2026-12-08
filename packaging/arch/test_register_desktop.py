#!/usr/bin/env python3
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

spec = importlib.util.spec_from_file_location(
    'register_desktop', Path(__file__).with_name('crux-browser-register-desktop.py'))
register = importlib.util.module_from_spec(spec)
spec.loader.exec_module(register)


class DesktopRegistrationTests(unittest.TestCase):
    def test_associations_preserve_defaults_and_other_apps(self):
        before = ('[Default Applications]\napplication/pdf=reader.desktop;\n'
                  '[Added Associations]\napplication/pdf=another.desktop;\n'
                  '[Removed Associations]\ntext/html=crux-browser.desktop;other.desktop;\n')
        after = register.add_associations(before, ['application/pdf', 'text/html'])
        self.assertIn('application/pdf=reader.desktop;', after)
        self.assertIn('application/pdf=another.desktop;crux-browser.desktop;', after)
        self.assertIn('text/html=other.desktop;', after)
        self.assertEqual(register.add_associations(after, ['application/pdf', 'text/html']), after)

    def test_empty_file_registers_every_type(self):
        after = register.add_associations('', ['application/pdf', 'text/html'])
        self.assertIn('[Added Associations]', after)
        self.assertNotIn('[Default Applications]', after)
        self.assertEqual(after.count('crux-browser.desktop;'), 2)

    def test_jsonc_comments_and_urls_survive(self):
        before = '{\n "personal": {"action":"https://example.test/"} // comment\n}\n'
        after = register.add_menu_entry(before)
        parsed = json.loads(register.uncomment(after))
        self.assertEqual(parsed['personal']['action'], 'https://example.test/')
        self.assertIn('// comment', after)
        self.assertEqual(parsed[register.MENU_ID], register.MENU_ENTRY)
        self.assertEqual(register.add_menu_entry(after), after)

    def test_empty_commented_menu_and_trailing_comma(self):
        for before in ['{\n // example { braces }\n}\n', '{"other":{},\n}\n']:
            after = register.add_menu_entry(before)
            self.assertIn(register.MENU_ID, after)
            self.assertEqual(register.add_menu_entry(after), after)

    def test_existing_user_customization_is_preserved(self):
        before = json.dumps({register.MENU_ID: {'label': 'My Crux'}})
        self.assertEqual(register.add_menu_entry(before), before)

    def test_registration_is_idempotent_and_keeps_backups(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            menu = root / 'omarchy/extensions/omarchy-menu.jsonc'
            menu.parent.mkdir(parents=True)
            menu.write_text('{\n// user menu\n}\n')
            (root / 'mimeapps.list').write_text('[Default Applications]\ntext/html=other.desktop;\n')
            desktop = root / 'crux.desktop'
            desktop.write_text('MimeType=application/pdf;text/html;\n')
            with patch.object(register.subprocess, 'run'):
                register.register(root, desktop)
                first = (menu.read_text(), (root / 'mimeapps.list').read_text())
                register.register(root, desktop)
            self.assertEqual(first, (menu.read_text(), (root / 'mimeapps.list').read_text()))
            self.assertTrue(menu.with_suffix('.jsonc.crux-backup').exists())
            self.assertIn('text/html=other.desktop;', (root / 'mimeapps.list').read_text())


if __name__ == '__main__':
    unittest.main()
