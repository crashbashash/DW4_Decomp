-- gbox03.lua
-- Runs when box group 3 of this stage is finished: sets flag 112. start.lua puts the group out only while that flag
-- is off, so this box does not come back when the stage is next set up, until another dungeon clears the flag.
be:FLGset(112, 1)
