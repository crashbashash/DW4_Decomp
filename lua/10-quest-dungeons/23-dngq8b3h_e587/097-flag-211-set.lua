-- gbox03.lua
-- Runs when box group 3 is finished and sets flag 211. start.lua puts this group (GBOX-H03) out only while the flag
-- is off, so this box does not stand there again when the party comes back to the stage.
be:FLGset(211, 1)
