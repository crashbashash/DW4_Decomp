-- gene04.lua
-- Runs when enemy group 4 is finished: sets flag 130, which keeps the area that starts this group from calling it
-- again.
be:FLGset(130, 1)
