-- gene04.lua
-- When enemy group 4 is finished, sets flag 103. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(103, 1)
