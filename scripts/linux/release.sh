# THIS SCRIPT SHOULD BE CALLED FROM PROJECT ROOT DIRECTORY!

# List of Python environments
python_envs=()

pyenv install 3.11
pyenv virtualenv 3.11 py311
python_envs+=("py311")

pyenv install 3.10
pyenv virtualenv 3.10 py310
python_envs+=("py310")

# https://github.com/pyenv/pyenv-virtualenv/issues/387
eval "$(pyenv init -)"
eval "$(pyenv virtualenv-init -)"

# # clone OpenZen
# git clone --recurse-submodules https://bitbucket.org/lpresearch/openzen.git
# cd openzen
mkdir -p build && cd build
cmake .. -DZEN_EXAMPLES=ON
cmake --build .

# build python bindings in the build/ directory
cp ../scripts/python/setup.py .
cp ../src/bindings/OpenZenPython.cpp .

build_with_python() {
    env_name=$1
    # build with specified python environment
    pyenv activate $env_name
    pip install pybind11
    python setup.py --sources=OpenZenPython.cpp --include_dirs=../include --library_dirs=.
    pyenv deactivate
}

# Loop over the Python environments and build python bindings
for env in "${python_envs[@]}"; do
    build_with_python "$env"
done

# create a release folder
cd ..

# Get the current date in the format YYYYMMDD
current_date=$(date +%Y%m%d)

# Get the latest commit hash
git_commit_hash=$(git rev-parse --short HEAD)

# Get the system name and architecture
system_name=$(lsb_release -si)
system_version=$(lsb_release -sr | sed 's/\.//')
system_arch=$(uname -m)
distro_info="${system_name}${system_version}-${machine_type}"

# Create the filename string
filename="OpenZen-${system_name}${system_version}-${system_arch}-${current_date}-${git_commit_hash}"
echo $filename

mkdir $filename && cd $filename

cp ../build/*.so .

mkdir -p cpp
cp ../build/examples/OpenZen* cpp/
echo "Please copy libOpenZen.so to the same directory before running cpp examples." > cpp/README.txt

mkdir -p python
find ../build/build/lib* -name "*.so" -exec cp {} python/ \;
echo "Please copy libOpenZen.so to the same directory, and run \`export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:.\` before running python script." > python/README.txt

cd ..
tar -czvf $filename.tar.gz ./$filename
