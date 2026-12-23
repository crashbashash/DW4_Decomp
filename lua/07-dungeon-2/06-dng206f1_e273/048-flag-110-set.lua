-- gbox01.lua
-- Runs when box group 1 of this stage, a single box, is finished: sets flag 110. start.lua puts the group out only
-- while that flag is off, so this box does not come back when the stage is next set up, until another dungeon clears
-- the flag.
be:FLGset(110, 1)
