There are lots of stub DLL projects in here.  The DLL forwarding part is generated using a tool, though slightly modified.
All the projects use code from the parent directory to implement the actual Audio Fix feature.

To create a new stub DLL project:
* Download "stubgen" from https://github.com/Francesco149/stubgen
* Run "Developer Command Prompt for VS"
* Create a new directory, switch to that directory
* Run stubgen from within that directory.  You want to run it on a system DLL (such as C:\windows\syswow64\version.dll)
* Using a tool like WinMerge, compare "dllmain.c" against one of the other stub projects.
  Most changes can be migrated over, but keep the function array `FARPROC original_funcs[..];`, and the block of code that assigns all the DLL functions.
* Copy-paste the .vcxproj file, but change the targetname for all four build types to match the DLL's base file name
* Rename the .vcxproj file
* Remove build.bat and any .bak files.
* Add the existing project to the solution in Visual Studio
