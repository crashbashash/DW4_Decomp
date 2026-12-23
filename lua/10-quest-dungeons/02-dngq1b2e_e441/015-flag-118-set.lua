-- gbox03.lua
-- Runs when box group 3 is finished. Sets flag 118 (the box of group 3 done), so that the start script does not put
-- this box into the stage again on a later visit. What was in it is not known from the scripts.
be:FLGset(118, 1)
