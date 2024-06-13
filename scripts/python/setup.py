import sys
from setuptools import setup, Extension
import pybind11
from pybind11.setup_helpers import build_ext

ext_modules = [
    Extension(
        'openzen',
        ['../../src/bindings/OpenZenPython.cpp'],
        include_dirs=[pybind11.get_include(), '../../include'],
        library_dirs=['../../build/Debug'],
        libraries=['OpenZen'],  # Link against libs (omit the 'lib' prefix and extension)
        language='c++',
        extra_compile_args=['/std:c++17']
    ),
]

setup(
    name='openzen',
    version='0.1',
    author='LP Research Inc.',
    author_email='support@lp-research.com',
    description='OpenZen Sensor Library\' Python Bindings',
    ext_modules=ext_modules,
    cmdclass={'build_ext': build_ext},
    zip_safe=False,
)
