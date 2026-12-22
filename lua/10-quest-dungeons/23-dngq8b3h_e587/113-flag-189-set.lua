-- gene03.lua
-- When enemy group 3 is finished, sets flag 189; the area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(189, 1)
