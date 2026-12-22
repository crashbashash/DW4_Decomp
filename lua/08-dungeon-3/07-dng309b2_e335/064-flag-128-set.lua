-- gene02.lua
-- Runs when enemy group 2 is finished: sets flag 128, which keeps the area that starts this group from calling it
-- again.
be:FLGset(128, 1)
