-- n_prmame_01v.lua
-- Trade talk of the second PrinceMamemon (copy 1) on the highest difficulty, started by hit_n_prmame.lua when a
-- player addresses him. He looks for three weapons and one armor and offers a fixed weapon or armor for the first one
-- player 1 has. If the player accepts, itemchange173.lua carries out the trade; with nothing to trade he only talks.

-- g_SItem... is what he wants, g_TItem... what he gives: DB the table, ID the row in it. 0 means nothing found yet.
-- itemchange173.lua reads them.
g_SItemDB = 0
funcOpenMessage("talk", "n_prmame", "プリンスマメモン")
if be:SYSctlDeviceFolder("IS", 0, "weapon", 28, 0, 0) == 1 then
    -- Has weapon 28, Long Sword delta: offers weapon 124, Meteor Force epsilon.
    mswk61715 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61715)
    mswk61716 = "TALKFONT02/font00/I<388>"
    funcOneMessage(mswk61716)
    mswk61717 = "TALKFONT02/font00/I<389>"
    funcOneMessage(mswk61717)
    g_SItemDB = "weapon"
    g_SItemID = 28
    g_TItemDB = "weapon"
    g_TItemID = 124
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 1, 0, 0) == 1 then
    -- Armor1 1, Brave Core beta, for weapon 249, Infinity epsilon.
    mswk61718 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61718)
    mswk61719 = "TALKFONT02/font00/I<390>"
    funcOneMessage(mswk61719)
    mswk61720 = "TALKFONT02/font00/I<391>"
    funcOneMessage(mswk61720)
    g_SItemDB = "armor1"
    g_SItemID = 1
    g_TItemDB = "weapon"
    g_TItemID = 249
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 74, 0, 0) == 1 then
    -- Weapon 74, Dragoon epsilon, for weapon 154, Dbl Rapier epsilon.
    mswk61721 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61721)
    mswk61722 = "TALKFONT02/font00/I<392>"
    funcOneMessage(mswk61722)
    mswk61723 = "TALKFONT02/font00/I<393>"
    funcOneMessage(mswk61723)
    g_SItemDB = "weapon"
    g_SItemID = 74
    g_TItemDB = "weapon"
    g_TItemID = 154
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 29, 0, 0) == 1 then
    -- Weapon 29, Long Sword epsilon, for armor2 32, EXP Board gamma.
    mswk61724 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61724)
    mswk61725 = "TALKFONT02/font00/I<394>"
    funcOneMessage(mswk61725)
    mswk61726 = "TALKFONT02/font00/I<395>"
    funcOneMessage(mswk61726)
    g_SItemDB = "weapon"
    g_SItemID = 29
    g_TItemDB = "armor2"
    g_TItemID = 32
else
    -- Player 1 has nothing he wants: he introduces himself, says goodbye and the talk is over.
    mswk61727 = "TALKFONT02/font00/I<396>"
    funcOneMessage(mswk61727)
    mswk61728 = "TALKFONT02/font00/I<397>"
    funcOneMessage(mswk61728)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
end
-- Something was found: the player is offered two answers.
if g_SItemDB ~= 0 then
    mswk61729 = "TALKFONT02/font01/I<71>"
    mswk61730 = "TALKFONT02/font02/I<72>"
    mswk61731 = "TALKFONT02/font00/I<398>"
    mswk61732 = "TALKFONT02/font00/I<399>"
    funcChoiceMessage(mswk61729, mswk61730)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- First answer, accepted: itemchange173.lua takes the wanted item from player 1, gives the offered one and sets
    -- flag 388 (the middle of the quest Trader Hall).
    be:DMcase(0)
    funcOneMessage(mswk61731)
    be:DMsetLua("itemchange173.lua")
    -- Second answer, refused: he regrets it, the window closes and nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61732)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
    be:DMswtEnd()
end
be:DMrun()
