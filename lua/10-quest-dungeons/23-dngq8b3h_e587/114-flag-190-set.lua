-- gene04.lua
-- When enemy group 4 is finished, sets flag 190; the area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(190, 1)
