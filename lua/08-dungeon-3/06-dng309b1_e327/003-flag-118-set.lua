-- gbox06.lua
-- Runs when box group 6 (GBOX-06) is finished and sets flag 118. start.lua puts this box out only while the flag is
-- off, so it does not stand there again when the stage is loaded anew.
be:FLGset(118, 1)
