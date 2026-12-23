# Razor

## Build Instructions

Razor is built primarily using CMake once the project is cloned running the GenerateProjects-cmake.sh/bat will generate all the CMake files/folders.

There are some handy task included for those that use VSCode to make it as simple as selecting "Run Edge" to automatically then build the project otherwise use the usual cmake build command: ``cmake --build build/cmake --parallel`` to build the project.

> ### Not Advised (Soon to be removed)
>Razor can be built using premake in order to get it to run therefore to build the project please download premake and extract the file to this directory you will create in $(RepoRoot)/vendor/bin/premake. 
>
>You can download premake from here https://premake.github.io/download/
>
>After this you will be able to run the GenerateProjectFiles.bat and this will build the .sln files for you. However the premake build pipeline has been shelved so I would not recommend.

All libraries required for this project are included as submodules in Razor/vendor.

After cloning run ``git submodule update --init --recursive to download them.``

Both Linux and Windows are supported however main development is done primarily on Linux so it is most stable.

## Current State

The engine is still very much in it's infancy stage however you can:
- Create a game project
- Create entities and add components to them
- Script your own systems to act on components
- Run the game scene within the editor
- Build the project and run as it's own executable

### Before creating project

![Empty project view](images/empty_project.png)

### After opening Sandbox project

![Sandbox project view](images/sandbox_project.png)

## Performance Logging
Under scripts/ you'll find a profile.sh that can be ran in order to record CPU time for different processes and then have it generated into a Flamegraph the scripts stackcollapse-perf.pl and flamegraph.pl come from the flamegraph repository here https://github.com/brendangregg/flamegraph .
