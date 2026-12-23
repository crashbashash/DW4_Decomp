-- gbox06.lua
-- When box group 6 (GBOX-06, one box with something in it) is finished, sets flag 198. start.lua puts the group there
-- only while this flag is off, so this opened box does not stand there again when the stage is next loaded.
be:FLGset(198, 1)
