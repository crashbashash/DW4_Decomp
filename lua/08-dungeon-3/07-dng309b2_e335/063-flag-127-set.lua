-- gene01.lua
-- Runs when enemy group 1 is finished: sets flag 127, which keeps the two areas that start this group from calling it
-- again.
be:FLGset(127, 1)
