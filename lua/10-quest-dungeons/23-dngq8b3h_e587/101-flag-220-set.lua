-- gbox12.lua
-- Runs when box group 12 is finished and sets flag 220. start.lua puts this group (GBOX-H12) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(220, 1)
