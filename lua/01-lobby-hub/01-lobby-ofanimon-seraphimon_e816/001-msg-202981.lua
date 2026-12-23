-- bML02057.lua
-- Answer to the second topic in the equipment staff member's menu (bML02055), the Armor Slot: it holds only one armor
-- board of the matching kind, and a board with Mods can take up to five types of ability chips. Then bML02060 offers
-- to return to the topics or end the talk.
mswk202981 = "TALKFONT02/font00/I<134>"
funcOneMessage(mswk202981)
mswk202982 = "TALKFONT02/font00/I<135>"
funcOneMessage(mswk202982)
be:DMsetLua("bML02060.lua")
be:DMrun()
