-- gbox03.lua
-- Runs when box group 3 (GBOX-03) is finished and sets flag 115. start.lua puts this box out only while the flag is
-- off, so it does not stand there again when the stage is loaded anew.
be:FLGset(115, 1)
