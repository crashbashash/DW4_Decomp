-- gene16.lua
-- When enemy group 16 is finished, sets flag 115. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(115, 1)
