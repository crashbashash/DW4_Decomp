-- gene03.lua
-- Runs when enemy group 3 is finished: sets flag 129, which keeps the area that starts this group from calling it
-- again.
be:FLGset(129, 1)
