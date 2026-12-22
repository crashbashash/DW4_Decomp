-- gene05.lua
-- When enemy group 5 is finished, sets flag 191; the area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(191, 1)
