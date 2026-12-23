-- gbox10.lua
-- Runs when box group 10 (GBOX-10) is finished and sets flag 122. start.lua puts this box out only while the flag is
-- off, so it does not stand there again when the stage is loaded anew.
be:FLGset(122, 1)
