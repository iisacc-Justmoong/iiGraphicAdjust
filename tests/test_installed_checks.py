"""The installed checks must preserve existing manifests and test builds."""
from pathlib import Path
import unittest
import installed_checks as checks
import ii_file_provider as provider

class InstalledChecksPolicy(unittest.TestCase):
    def test_builder_build_must_belong_to_project(self):
        # iiSDKBuilder keeps the project build below build/kits; accept it only
        # when its own cache names this source and reject escape or a mismatch.
        owner = Path.cwd() / "builder-path-policy"
        source = owner / "source"
        nested = source / "build/kits/host/Release/sdk/iiGraphicAdjust/isolated/build"
        other = owner / "outside"
        nested.mkdir(parents=True)
        other.mkdir(parents=True)
        cache = nested / "CMakeCache.txt"
        cache.write_text("CMAKE_HOME_DIRECTORY:INTERNAL=" + str(source) + "\n")
        try:
            self.assertEqual(checks.verified_build_directory(source, nested), nested.resolve())
            with self.assertRaises(ValueError): checks.verified_build_directory(source, other)
            cache.write_text("CMAKE_HOME_DIRECTORY:INTERNAL=" + str(other) + "\n")
            with self.assertRaises(ValueError): checks.verified_build_directory(source, nested)
        finally:
            import shutil
            shutil.rmtree(owner)

    def test_manifest_redirect_requires_exact_paths(self):
        build, workspace = Path("/project/build"), Path("/project/resources/.t/abcd")
        text = (build / "install_local_manifest.txt").as_posix() + "\n" + (build / "${CMAKE_INSTALL_MANIFEST}").as_posix()
        self.assertNotIn(build.as_posix(), checks.redirect_manifest(text, build, workspace))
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
