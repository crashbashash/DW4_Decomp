-- gbox05.lua
-- Runs when box group 5 of this stage is finished: sets flag 114. start.lua puts the group out only while that flag
-- is off, so this box does not come back when the stage is next set up, until another dungeon clears the flag.
be:FLGset(114, 1)
