-- gbox15.lua
-- Runs when box group 15 is finished and sets flag 223. start.lua puts this group (GBOX-H15) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(223, 1)
