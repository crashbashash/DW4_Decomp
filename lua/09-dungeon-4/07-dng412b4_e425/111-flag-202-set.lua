-- gbox19.lua
-- Runs when box group 19 (GBOX-19, one box with something in it) is finished. Sets flag 202, which records this: the
-- stage's start script puts this box out only while the flag is off, so it does not stand there again on the next
-- visit.
be:FLGset(202, 1)
