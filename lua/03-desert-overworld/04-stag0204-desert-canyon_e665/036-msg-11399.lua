-- n_recorder_01.lua
-- Plays the message of the second recorder (n_recorder) in the desert canyon: two pages in a message window, one
-- after the other.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11399 = "TALKFONT01/font00/I<15>"
        funcOneMessage(mswk11399)
        mswk11400 = "TALKFONT01/font00/I<16>"
        funcOneMessage(mswk11400)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
