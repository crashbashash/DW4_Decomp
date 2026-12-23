-- gbox02.lua
-- When box group 2 (GBOX-02, one box with something in it) is finished, sets flag 130, so that the stage's start
-- script does not put this box there again on a later visit.
be:FLGset(130, 1)
