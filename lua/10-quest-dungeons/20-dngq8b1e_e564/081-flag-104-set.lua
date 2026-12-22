-- gene05.lua
-- When enemy group 5 is finished, sets flag 104. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(104, 1)
