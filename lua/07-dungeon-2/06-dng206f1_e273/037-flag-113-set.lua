-- gbox04.lua
-- Runs when box group 4 of this stage is finished: sets flag 113. start.lua puts the group out only while that flag
-- is off, so this box does not come back when the stage is next set up, until another dungeon clears the flag.
be:FLGset(113, 1)
