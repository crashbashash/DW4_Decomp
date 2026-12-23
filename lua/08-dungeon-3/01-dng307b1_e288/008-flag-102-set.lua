-- gene03.lua
-- Runs when enemy group 3, which comes once box group 1 is finished, is beaten: sets flag 102 to record it. The boxes
-- of group 1 are not set up again once both they and this enemy group are finished.
be:FLGset(102, 1)
