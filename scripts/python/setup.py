import argparse

from setuptools import setup, Extension
import pybind11
from pybind11.setup_helpers import build_ext

parser = argparse.ArgumentParser()
# Add the arguments
parser.add_argument('--sources', metavar='sources', type=str, nargs='+', required=True,
                    help='the sources to compile')
parser.add_argument('--include_dirs', metavar='include_dirs', type=str, nargs='+', required=True,
                    help='the directories of the includes')
parser.add_argument('--library_dirs', metavar='library_dirs', type=str, nargs='+', required=True,
                    help='the directories of the libraries')

# Parse the arguments
args = parser.parse_args()

# Get platform information
import platform
extra_compile_args = []

if platform.system() == 'Windows':
    extra_compile_args = ['/std:c++17']
elif platform.system() == 'Linux':
    extra_compile_args = ['-std=c++17']
else:
    print("Unsupported system")
    exit(1)

ext_modules = [
    Extension(
        'openzen',
        args.sources, # ['OpenZenPython.cpp']
        include_dirs=[pybind11.get_include()] + args.include_dirs, # '../../include'
        library_dirs=args.library_dirs,   # ['../../build']
        libraries=['OpenZen'],  # Link against libs (omit the 'lib' prefix and extension)
        language='c++',
        extra_compile_args=extra_compile_args,
    ),
]

setup(
    name='openzen',
    version='0.1',
    author='LP Research Inc.',
    author_email='support@lp-research.com',
    description='OpenZen Sensor Library Python Bindings',
    ext_modules=ext_modules,
    script_args=['build_ext'],
    cmdclass={'build_ext': build_ext},
    zip_safe=False,
)
