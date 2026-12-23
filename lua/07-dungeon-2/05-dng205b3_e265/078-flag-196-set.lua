-- gbox04.lua
-- When box group 4 (GBOX-04, one box with something in it) is finished, sets flag 196. start.lua puts the group there
-- only while this flag is off, so this opened box does not stand there again when the stage is next loaded.
be:FLGset(196, 1)
