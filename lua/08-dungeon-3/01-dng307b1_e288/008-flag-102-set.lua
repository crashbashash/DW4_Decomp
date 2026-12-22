-- gene03.lua
-- Runs when enemy group 3 is finished: sets flag 102. While that flag is off, the stage's start clears flag 109, so
-- that box group 1, whose end calls enemy group 3, is set up again.
be:FLGset(102, 1)
