# Python Build Script
This documentation will guide you to quickly generate OpenZen Python library. Before building Python bindings, you should have `OpenZen.dll` generated in your `build` directory.

## Preparation

1. prepare python virtual environment following [this post](https://stackoverflow.com/a/74551727). The folder structure would be in `"../../../python-venv/py<versionNumber>` format.
2. in the python virtual environment, `pip install pybind11`

## Build release

1. in powershell, set variable `$pythonVenvDir = "../../../python-venv"`
2. call `.\release.ps1 py311`