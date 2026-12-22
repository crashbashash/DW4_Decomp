-- gene22.lua
-- When enemy group 22 is finished, sets flag 121. The area that starts this group does so only while the flag is off,
-- so the group does not come again.
be:FLGset(121, 1)
