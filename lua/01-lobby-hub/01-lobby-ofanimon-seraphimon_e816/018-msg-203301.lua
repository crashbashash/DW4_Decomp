-- bML02072.lua
-- Answer to the third topic in the battle system staff member's menu (bML02069), MP techniques: they damage enemies,
-- which ones can be learned depends on the Digimon, and a higher MP skill rank gives attack techniques more spheres
-- and more damage. Then bML02073 offers to return to the topics or end the talk.
mswk203301 = "TALKFONT02/font00/I<164>"
funcOneMessage(mswk203301)
mswk203302 = "TALKFONT02/font00/I<165>"
funcOneMessage(mswk203302)
mswk203303 = "TALKFONT02/font00/I<166>"
funcOneMessage(mswk203303)
mswk203304 = "TALKFONT02/font00/I<167>"
funcOneMessage(mswk203304)
be:DMsetLua("bML02073.lua")
be:DMrun()
