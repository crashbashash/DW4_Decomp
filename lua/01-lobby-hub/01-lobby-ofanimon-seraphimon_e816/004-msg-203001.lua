-- bML02059.lua
-- Answer to the fourth topic in the equipment staff member's menu (bML02055), equipping weapon units: units already
-- in the Weapon Slot can be swapped in the status screen or at the Digi-Lab, but emptying the slot or exchanging a
-- unit from the Device Folder is only possible at the Digi-Lab. Then bML02060 offers to return to the topics or end
-- the talk.
mswk203001 = "TALKFONT02/font00/I<138>"
funcOneMessage(mswk203001)
mswk203002 = "TALKFONT02/font00/I<139>"
funcOneMessage(mswk203002)
be:DMsetLua("bML02060.lua")
be:DMrun()
