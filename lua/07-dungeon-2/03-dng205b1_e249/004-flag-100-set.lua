-- gene01.lua
-- Runs when enemy group 1 is finished and sets flag 100. The group is started only while that flag is off, so it does
-- not come again.
be:FLGset(100, 1)
