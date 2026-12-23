-- gbox10.lua
-- Runs when box group 10 of this stage is finished: sets flag 119. start.lua puts the group out only while that flag
-- is off, so this box does not come back when the stage is next set up, until another dungeon clears the flag.
be:FLGset(119, 1)
