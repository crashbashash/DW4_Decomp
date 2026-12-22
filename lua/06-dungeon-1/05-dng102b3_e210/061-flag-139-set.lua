-- gene01.lua
-- Runs when enemy group 1 is finished and sets flag 139, so that the group does not come again: its area starts it
-- only while the flag is off.
be:FLGset(139, 1)
