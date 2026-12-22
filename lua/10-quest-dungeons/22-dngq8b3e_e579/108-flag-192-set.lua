-- gene06.lua
-- When enemy group 6 is finished, sets flag 192. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(192, 1)
