-- gene01.lua
-- When enemy group 1 is finished, sets flag 187; the area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(187, 1)
