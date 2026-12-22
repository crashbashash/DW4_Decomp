-- gene21.lua
-- When enemy group 21 is finished, sets flag 120. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(120, 1)
