# CI validation

The Windows job uses the Windows Server 2022 hosted image and Visual Studio 2022 to configure, build the editor and run the existing engine tests.

The Linux job is a portability smoke test using Ninja and the system X11/OpenGL development packages. Assimp is disabled in this job to keep the build bounded; it remains enabled by default for the Windows editor build.

A green CI run verifies compilation and automated tests on hosted runners. It does not replace performance profiling on the target Intel Core i3-M 370 / 8 GB machine.
