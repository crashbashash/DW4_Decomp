-- n_leomon_00.lua
-- Talk with Leomon in the lobby, started by hit_n_leomon.lua when a player hits him. What he says goes by the
-- chapter: Death Valley open and Leomon freed (flags 2 and 20), its boss beaten (flag 3), or Dry Land open (flag 4)
-- while flag 82 is off. What flag 82 stands for is not known. In Dry Land's chapter two talks take turns.

-- Flag 2: Death Valley is open; flag 20: Leomon is free, Goblin Fortress is done. He tells that he went into the Doom
-- Server and remembers nothing after that.
if be:FLGisOn(2) == 1 and be:FLGisOn(20) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10405 = "TALKFONT02/font00/I<244>"
        funcOneMessage(mswk10405)
        mswk10406 = "TALKFONT02/font00/I<245>"
        funcOneMessage(mswk10406)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    else
        -- The developers' warning for a gap in the conditions; never reached here and shows nothing.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 3: Death Valley's boss is beaten. He speaks of the protection system's start program and the Emergency
-- consoles, but not where they all are.
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10407 = "TALKFONT02/font00/I<246>"
        funcOneMessage(mswk10407)
        mswk10408 = "TALKFONT02/font00/I<247>"
        funcOneMessage(mswk10408)
        mswk10409 = "TALKFONT02/font00/I<248>"
        funcOneMessage(mswk10409)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 4: Dry Land is open. With flag 82 on he says nothing in this chapter; what flag 82 stands for is not known.
elseif be:FLGisOn(4) == 1 and be:FLGisOn(82) == 0 then
    -- Flag 611 only remembers which of the two talks comes next. First talk: the desert, its four towers and the X
    -- Virus.
    if be:FLGisOn(611) == 0 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10410 = "TALKFONT02/font00/I<249>"
        funcOneMessage(mswk10410)
        mswk10411 = "TALKFONT02/font00/I<250>"
        funcOneMessage(mswk10411)
        mswk10412 = "TALKFONT02/font00/I<251>"
        funcOneMessage(mswk10412)
        mswk10413 = "TALKFONT02/font00/I<252>"
        funcOneMessage(mswk10413)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
        -- The next time he is spoken to, the other talk comes.
        be:FLGset(611, 1)
    -- Second talk: traps inside the red gate, and weapons that grow heavier in the dungeons.
    elseif be:FLGisOn(611) == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10414 = "TALKFONT02/font00/I<253>"
        funcOneMessage(mswk10414)
        mswk10415 = "TALKFONT02/font00/I<254>"
        funcOneMessage(mswk10415)
        mswk10416 = "TALKFONT02/font00/I<255>"
        funcOneMessage(mswk10416)
        mswk10417 = "TALKFONT02/font00/I<256>"
        funcOneMessage(mswk10417)
        mswk10418 = "TALKFONT02/font00/I<257>"
        funcOneMessage(mswk10418)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
        -- Back to the first talk for the next time. No other script of this stage asks for flag 611.
        be:FLGset(611, 0)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
