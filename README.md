This is a decompilation of a big portion (actually, TWO) from the executable of the windows of the game Final Fantasy VII.
They are the most generals/low-level functions used by the main and the sub programs.

From a virtual address point of view, this is:

0x0065FAC0 ~ 0x006BF4E0 : FF7LIB

0x00740D80 ~ 0x0074BA80 : FF7SND


FF7SND is the bgm and sfx management library, and FF7LIB is ... well, all you can think of: 2D and 3D graphics, model animation, file system, memory, ...
If even contains a full Software graphic library (with lot of asm functions for performance purpose).

There is also a lot of unused code. Some of it was used to convert the data from the PlayStation version to this one, some other (dx_3D2D.cpp for instance) may be leftovers of a first attempt at porting that was replaced with better functions, who knows?

Well, as usually with my work, this may be hard to read but hey, this is fun right ?

Once you build the two libraries, they can be used directly with the 3 other projects I already uploaded:
https://github.com/ergonomy-joe/ff7-coaster

https://github.com/ergonomy-joe/ff7-worldmap

https://github.com/ergonomy-joe/ff7-chocobo

Have Fun !

ergonomy_joe 2026/12/08
