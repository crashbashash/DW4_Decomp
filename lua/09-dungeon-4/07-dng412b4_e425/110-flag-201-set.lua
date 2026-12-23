-- gbox18.lua
-- Runs when box group 18 (GBOX-18, one box with something in it) is finished. Sets flag 201, which records this: the
-- stage's start script puts this box out only while the flag is off, so it does not stand there again on the next
-- visit.
be:FLGset(201, 1)
