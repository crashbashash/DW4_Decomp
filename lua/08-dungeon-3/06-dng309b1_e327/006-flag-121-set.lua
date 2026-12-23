-- gbox09.lua
-- Runs when box group 9 (GBOX-09) is finished and sets flag 121. start.lua puts this box out only while the flag is
-- off, so it does not stand there again when the stage is loaded anew.
be:FLGset(121, 1)
