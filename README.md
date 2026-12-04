# CEDA - internal modular cheat base for l4d2
The main goal is to have simple and clean code & architecture for newbie hackers
while having a great module system inspired by aw 5.1.13 🌹🌹🌹

# Note! There is no .sln or .vcxproj files because it uses different build system instead of visual studio one's (cmake + ninja)

### Current features:
* **ESP** & **Bhop**
* **Dual build system with cmake**

### Third party:
* **RmlUi** - menu
* **spdlog** - logging
* **PolyHookV2** - hooking 

### How to launch debug mode:
  via launch.json,
  for example:
  ```json
  {
    "configurations": [
        {
            "name": "Run l4d2 (Windowed)",
            "type": "cppvsdbg",
            "request": "launch",
            "program": "left4dead2.exe",
            "args": [
                "-game",
                "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Left 4 Dead 2\\left4dead2",
                "-insecure",
                "-windowed",
                "-nomaster",
                "-w",
                "1920",
                "-h",
                "1080",
                "-novid",
                "-multirun",
                "+map",
                "tumtara"
            ],
            "cwd": "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Left 4 Dead 2",
        }
    ]
}
  ```

### How to build it:
* 1)Ensure that you've installed cmake & ninja & clang/msvc
* 2)Clone this repository and choose what configuration to build to:
* **Debug**
* **Release**

*note: I recommend building with clang-cl because polyhook passes an msvc styled cmake args and you'll end up having "no such file or directory" or "unknown argument"*

### Code style:
Don't think much of it. It'll get refactored soon anyway.

### :pray: Big THX to:  
* **yokahahahaha**: source of aw 5.1.13
* **cafeed28**: rmlui dx9 rendering backend


