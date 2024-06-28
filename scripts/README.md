# Description

## Windows

The script is for properly configured local build servers. A repository environment variable, `pythonVenvDir`, is required to point to the directory containing Python virtual environments. Each Python virtual environment is in its own directory, etc. `py311` for Python 3.11. 

For information on creating a Python virtual environment, refer to this [post](https://stackoverflow.com/questions/70422866/how-to-create-a-venv-with-a-different-python-version/74551727#74551727).

An access token has to be added to the repository, and store the token in an repository variable `BITBUCKET_ACCESS_TOKEN`. This is used when the pipeline runner tries to upload built artifacts to the download section.

## Linux

It contains a script for remote build task using Ubuntu docker image. Please refer to the `bitbucket=pipelines.yml` for more detail. 