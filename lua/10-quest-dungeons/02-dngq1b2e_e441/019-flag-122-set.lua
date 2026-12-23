-- gbox07.lua
-- Runs when box group 7 is finished. Sets flag 122 (the box of group 7 done), so that the start script does not put
-- this box into the stage again on a later visit. What was in it is not known from the scripts.
be:FLGset(122, 1)
