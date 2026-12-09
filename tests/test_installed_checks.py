"""The installed checks must preserve existing manifests and test builds."""
from pathlib import Path
import unittest
import installed_checks as checks
import ii_file_provider as provider

class InstalledChecksPolicy(unittest.TestCase):
    def test_build_location_accepts_nested_builder_output_and_rejects_escapes(self):
        owner = Path.cwd() / "build-location-policy"
        root, nested, outside = owner / "build", owner / "build/kits/host", owner / "outside"
        provider.mkdir(nested, parents=True, exist_ok=False)
        provider.mkdir(outside, exist_ok=False)
        link = root / "external"
        try:
            self.assertEqual(checks.project_build(owner, root), root.resolve())
            self.assertEqual(checks.project_build(owner, nested), nested.resolve())
            with self.assertRaises(ValueError): checks.project_build(owner, outside)
            try:
                link.symlink_to(outside, target_is_directory=True)
            except OSError:
                pass
            else:
                with self.assertRaises(ValueError): checks.project_build(owner, link)
                link.unlink()
        finally:
            if link.is_symlink(): link.unlink()
            nested.rmdir(); (root / "kits").rmdir(); root.rmdir(); outside.rmdir(); owner.rmdir()

    def test_manifest_redirect_requires_exact_paths(self):
        build, workspace = Path("/project/build"), Path("/project/resources/.t/abcd")
        text = str(build / "install_local_manifest.txt") + "\n" + str(build / "${CMAKE_INSTALL_MANIFEST}")
        self.assertNotIn(str(build), checks.redirect_manifest(text, build, workspace))
        with self.assertRaises(ValueError):
            checks.redirect_manifest(text + "\n" + text, build, workspace)

    def test_existing_consumer_build_is_not_overwritten(self):
        owner = Path.cwd() / "consumer-policy"
        provider.mkdir(owner, exist_ok=False)
        try:
            existing = checks.reserve_build(owner, "abcd")
            with self.assertRaises(FileExistsError): checks.reserve_build(owner, "abcd")
            with self.assertRaises(ValueError): checks.reserve_build(owner, "../escape")
            self.assertTrue(existing.is_dir())
            existing.rmdir()
        finally:
            owner.rmdir()

if __name__ == "__main__":
    unittest.main()
