-- gbox11.lua
-- Runs when box group 11 is finished and sets flag 219. start.lua puts this group (GBOX-H11) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(219, 1)
