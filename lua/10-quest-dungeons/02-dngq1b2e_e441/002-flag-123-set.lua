-- gbox08.lua
-- Runs when box group 8 is finished. Sets flag 123 (the box of group 8 done), so that the start script does not put
-- this box into the stage again on a later visit. What was in it is not known from the scripts.
be:FLGset(123, 1)
