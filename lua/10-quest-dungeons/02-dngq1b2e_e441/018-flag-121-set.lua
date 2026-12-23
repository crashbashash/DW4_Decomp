-- gbox06.lua
-- Runs when box group 6 is finished. Sets flag 121 (the box of group 6 done), so that the start script does not put
-- this box into the stage again on a later visit. What was in it is not known from the scripts.
be:FLGset(121, 1)
