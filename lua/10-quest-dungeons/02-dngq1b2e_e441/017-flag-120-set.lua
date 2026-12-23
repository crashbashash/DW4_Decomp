-- gbox05.lua
-- Runs when box group 5 is finished. Sets flag 120 (the box of group 5 done), so that the start script does not put
-- this box into the stage again on a later visit. What was in it is not known from the scripts.
be:FLGset(120, 1)
