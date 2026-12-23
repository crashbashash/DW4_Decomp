-- gbox02.lua
-- Runs when box group 2 is finished and sets flag 132. start.lua puts this box out only while the flag is off, so it
-- does not stand there again when the stage is next set up.
be:FLGset(132, 1)
