"""Configure the real project with a Windows-style home without installing it."""
import os
from pathlib import Path
import subprocess
import sys

cmake, source, parent, generator, compiler, toolchain, core = sys.argv[1:]
home = os.environ.get('USERPROFILE') or os.environ['HOME']
env = dict(os.environ, HOME=home.replace('/', '\\'))
build = Path(parent) / 'windows-home-configure' / 'build'
command = [cmake, '-S', source, '-B', str(build), '-G', generator,
           '-DBUILD_TESTING=OFF', '-DCMAKE_BUILD_TYPE=Release',
           f'-DCMAKE_CXX_COMPILER={compiler}', f'-DiiSDKCore_DIR={core}']
if toolchain:
    command.append(f'-DCMAKE_TOOLCHAIN_FILE={toolchain}')
subprocess.run(command, env=env, check=True, timeout=110)
