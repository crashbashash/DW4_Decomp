-- gbox08.lua
-- Runs when box group 8 (GBOX-08) is finished and sets flag 120. start.lua puts this box out only while the flag is
-- off, so it does not stand there again when the stage is loaded anew.
be:FLGset(120, 1)
