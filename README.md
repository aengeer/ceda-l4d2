# CEDA - internal modular cheat base for l4d2
The main goal is to have simple and clean code & architecture for newbie hackers
while having a great module system inspired by aw 5.1.13 🌹🌹🌹

# Note! There is no .sln or .vcxproj files because the it uses different build system instead of visual studio one's (I mean cmake + ninja cmake gen)

### Current features:
**ESP** & **Bhop**


### How to launch debug mode:
Although the project already have logging framework in it you should launch your 
game via launch.json and choose type of launching (e.g. cppvsdbg) and you got it!


### How to build it:
1)Ensure that you've installed cmake & ninja & clang/msvc
Clone this repository and choose what configuration to build to:
**Debug**
**Release**

*note: I recommend building with clang-cl because polyhook passes an msvc styled cmake args and you'll end up having "no such file or directory" or "unknown argument"*

### :pray: Big THX to:  
**yokahahahaha**: source of aw 5.1.13
**cafeed28**: rmlui dx9 rendering backend


