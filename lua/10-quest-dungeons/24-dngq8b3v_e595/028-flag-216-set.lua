-- gbox08.lua
-- Runs when box group 8 is finished and sets flag 216, so that this box does not come again: the stage's start script
-- starts the group (GBOX-V08) only while the flag is off. It opens no door and changes nothing else.
be:FLGset(216, 1)
