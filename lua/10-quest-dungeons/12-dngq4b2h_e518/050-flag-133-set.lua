-- gbox03.lua
-- Runs when box group 3 is finished and sets flag 133. start.lua puts this box out only while the flag is off, so it
-- does not stand there again when the stage is next set up.
be:FLGset(133, 1)
