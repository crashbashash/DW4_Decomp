-- gene20.lua
-- When enemy group 20 is finished, sets flag 119. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(119, 1)
