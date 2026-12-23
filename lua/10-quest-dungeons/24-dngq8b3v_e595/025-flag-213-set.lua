-- gbox05.lua
-- Runs when box group 5 is finished and sets flag 213, so that this box does not come again: the stage's start script
-- starts the group (GBOX-V05) only while the flag is off. It opens no door and changes nothing else.
be:FLGset(213, 1)
