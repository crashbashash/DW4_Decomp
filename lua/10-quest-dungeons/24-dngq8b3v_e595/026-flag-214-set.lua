-- gbox06.lua
-- Runs when box group 6 is finished and sets flag 214, so that this box does not come again: the stage's start script
-- starts the group (GBOX-V06) only while the flag is off. It opens no door and changes nothing else.
be:FLGset(214, 1)
