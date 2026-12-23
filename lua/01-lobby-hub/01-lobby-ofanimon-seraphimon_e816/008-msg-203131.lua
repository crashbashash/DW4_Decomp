-- bML02063.lua
-- Answer to the first topic in the menu of the ability and chip equipment staff member (bML02062), equipping ability
-- chips: six pages saying that chips go into the Mods of weapon units and armor boards, that items with Mods are
-- rare, and that only equipped items can take chips. Then bML02067 offers to return to the topics or end the talk.

-- Pages 1 to 3: chips go into the Mods of weapon units and armor boards; such items are rare, and some have more than
-- three Mods.
mswk203131 = "TALKFONT02/font00/I<144>"
funcOneMessage(mswk203131)
mswk203132 = "TALKFONT02/font00/I<145>"
funcOneMessage(mswk203132)
mswk203133 = "TALKFONT02/font00/I<146>"
funcOneMessage(mswk203133)
-- Pages 4 to 6: the item must be equipped at the time, and a weapon unit must be in the first Weapon Slot.
mswk203134 = "TALKFONT02/font00/I<147>"
funcOneMessage(mswk203134)
mswk203135 = "TALKFONT02/font00/I<148>"
funcOneMessage(mswk203135)
mswk203136 = "TALKFONT02/font00/I<149>"
funcOneMessage(mswk203136)
be:DMsetLua("bML02067.lua")
be:DMrun()
