-- gene07.lua
-- When enemy group 7 is finished, sets flag 193. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(193, 1)
