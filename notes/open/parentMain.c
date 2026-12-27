// parentMain (ct/game/logic/src/nd_people.c, 720 bytes): 16 of 180 instructions differ, all of them only by registers
// The original has num in s3, the address of a copy of nlLength's in s4 and ninzu in s5; ours has ninzu in s3, num in s4 and the address in s5. So ninzu weighs less there than here.
// The records also have a block more than ours, without a variable, behind the call of nlLength: a local that left no trace could stand there.
// Tried: the first loop with `if (flag < 0)` first (31 instructions differ), with one and with two `continue` (35), with `flag > 0` first (45); `num` and `i` set in the other order,
// and about ten more forms of the two loops. Sony's vector types with `aligned(16)` change nothing in any of the open functions.

/*
================
parentMain

Updates active pedestrians in a spawn group each frame, places unspawned ones
when the group comes into range ahead of the taxi, and closes the group once far behind
================
*/
static void parentMain(Parent *parent)
{
    int i;
    int num;
    int ninzu = 0;
    int m_bit;
    CAR_DATA *cd;
    Uint32 manage_bitno;
    NLpoint3 pv;
    Float bw_dis;

    cd = Car_Data;

    for (i = num = 0; i < parent->defpos->num; i++) {
        if (parent->people[i].flag >= 0) {
            if (parent->people[i].flag != 0) {
                peopleMain(&parent->people[i]);
            }
        } else {
            num++;
        }
    }

    nlPushUnitMatrix();
    nlLoadMatrix(&pp_Car_Mat);
    nlCalcPoint(&parent->defpos->pos, &pv);
    nlPopMatrix(1);
    bw_dis = nlLength(&parent->defpos->pos, &cd->pd.pos);

    if (bw_dis < 1000.0f && pv.z < 0.0f) {
        for (i = 0; i < 6 && num > 0 && ninzu < parent->defpos->num; i++) {
            if (parent->people[ninzu].flag == -1) {
                if (SetPeople(parent, ninzu) == 1) {
                    num--;
                    ninzu++;
                    parent->birth++;
                }
            }
        }
    } else if (pv.z > 1200.0f) {
        m_bit = parent->tbl_no % 32;
        if (m_bit > 0) {
            manage_bitno = 1 << (m_bit - 1);
        } else {
            manage_bitno = 0;
        }
        PointManager[parent->tbl_no >> 5] &= ~manage_bitno;
        Num_People -= parent->birth;
        nlCloseEvent(parent);
    }
}
