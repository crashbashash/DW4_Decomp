-- gene17.lua
-- When enemy group 17 is finished, sets flag 116. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(116, 1)
