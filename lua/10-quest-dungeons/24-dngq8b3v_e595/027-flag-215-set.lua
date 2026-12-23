-- gbox07.lua
-- Runs when box group 7 is finished and sets flag 215, so that this box does not come again: the stage's start script
-- starts the group (GBOX-V07) only while the flag is off. It opens no door and changes nothing else.
be:FLGset(215, 1)
