-- gbox05.lua
-- When box group 5 (GBOX-05, one box with something in it) is finished, sets flag 197. start.lua puts the group there
-- only while this flag is off, so this opened box does not stand there again when the stage is next loaded.
be:FLGset(197, 1)
