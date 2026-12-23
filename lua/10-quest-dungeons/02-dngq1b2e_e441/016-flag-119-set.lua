-- gbox04.lua
-- Runs when box group 4 is finished. Sets flag 119 (the box of group 4 done), so that the start script does not put
-- this box into the stage again on a later visit. What was in it is not known from the scripts.
be:FLGset(119, 1)
