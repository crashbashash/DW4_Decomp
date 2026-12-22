-- gene03.lua
-- When enemy group 3 is finished, sets flag 258, so that the group does not come again: it is started only while the
-- flag is off.
be:FLGset(258, 1)
