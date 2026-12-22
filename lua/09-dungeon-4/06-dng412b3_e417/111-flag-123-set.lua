-- gene24.lua
-- When enemy group 24 is finished, sets flag 123. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(123, 1)
