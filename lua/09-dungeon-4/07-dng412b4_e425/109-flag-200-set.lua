-- gbox17.lua
-- Runs when box group 17 (GBOX-17, one box with something in it) is finished. Sets flag 200, which records this: the
-- stage's start script puts this box out only while the flag is off, so it does not stand there again on the next
-- visit.
be:FLGset(200, 1)
