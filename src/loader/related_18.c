/* Shared instruction families, checked with Xbox MSVC 16.00.10224.00.
   Function suffixes identify the target module's original addresses. */
typedef unsigned long ts4_word;

ts4_word fn_83195278();
ts4_word fn_831953E0();
ts4_word ts4l_fn_831CC930();
ts4_word ts4l_is_id_165_to_167_831CC988();
void ts4l_fill_info_8319CB10();

ts4_word fn_833F5230(ts4_word a0)
{
    if ((ts4_word)(a0 & 0xffff) >= 48) {
        if ((ts4_word)(a0 & 0xffff) < 58) {
            return ((a0 & 0xffff) + -48);
        }
        if ((ts4_word)(a0 & 0xffff) < 65296) {
            if ((ts4_word)(a0 & 0xffff) >= 1632) {
                if ((ts4_word)(a0 & 0xffff) < 1642) {
                    return ((a0 & 0xffff) + -1632);
                }
                if ((ts4_word)(a0 & 0xffff) >= 1776) {
                    if ((ts4_word)(a0 & 0xffff) < 1786) {
                        return ((a0 & 0xffff) + -1776);
                    }
                    if ((ts4_word)(a0 & 0xffff) >= 2406) {
                        if ((ts4_word)(a0 & 0xffff) < 2416) {
                            return ((a0 & 0xffff) + -2406);
                        }
                        if ((ts4_word)(a0 & 0xffff) >= 2534) {
                            if ((ts4_word)(a0 & 0xffff) < 2544) {
                                return ((a0 & 0xffff) + -2534);
                            }
                            if ((ts4_word)(a0 & 0xffff) >= 2662) {
                                if ((ts4_word)(a0 & 0xffff) < 2672) {
                                    return ((a0 & 0xffff) + -2662);
                                }
                                if ((ts4_word)(a0 & 0xffff) >= 2790) {
                                    if ((ts4_word)(a0 & 0xffff) < 2800) {
                                        return ((a0 & 0xffff) + -2790);
                                    }
                                    if ((ts4_word)(a0 & 0xffff) >= 2918) {
                                        if ((ts4_word)(a0 & 0xffff) < 2928) {
                                            return ((a0 & 0xffff) + -2918);
                                        }
                                        if ((ts4_word)(a0 & 0xffff) >= 3174) {
                                            if ((ts4_word)(a0 & 0xffff) < 3184) {
                                                return ((a0 & 0xffff) + -3174);
                                            }
                                            if ((ts4_word)(a0 & 0xffff) >= 3302) {
                                                if ((ts4_word)(a0 & 0xffff) < 3312) {
                                                    return ((a0 & 0xffff) + -3302);
                                                }
                                                if ((ts4_word)(a0 & 0xffff) >= 3430) {
                                                    if ((ts4_word)(a0 & 0xffff) < 3440) {
                                                        return ((a0 & 0xffff) + -3430);
                                                    }
                                                    if ((ts4_word)(a0 & 0xffff) >= 3664) {
                                                        if ((ts4_word)(a0 & 0xffff) < 3674) {
                                                            return ((a0 & 0xffff) + -3664);
                                                        }
                                                        if ((ts4_word)(a0 & 0xffff) >= 3792) {
                                                            if ((ts4_word)(a0 & 0xffff) < 3802) {
                                                                return ((a0 & 0xffff) + -3792);
                                                            }
                                                            if ((ts4_word)(a0 & 0xffff) >= 3872) {
                                                                if ((ts4_word)(a0 & 0xffff) < 3882) {
                                                                    return ((a0 & 0xffff) + -3872);
                                                                }
                                                                if ((ts4_word)(a0 & 0xffff) >= 4160) {
                                                                    if ((ts4_word)(a0 & 0xffff) < 4170) {
                                                                        return ((a0 & 0xffff) + -4160);
                                                                    }
                                                                    if ((ts4_word)(a0 & 0xffff) >= 6112) {
                                                                        if ((ts4_word)(a0 & 0xffff) < 6122) {
                                                                            return ((a0 & 0xffff) + -6112);
                                                                        }
                                                                        if ((ts4_word)(a0 & 0xffff) >= 6160 && (ts4_word)(a0 & 0xffff) < 6170) {
                                                                            return ((a0 & 0xffff) + -6160);
                                                                        }
                                                                        return -1;
                                                                    }
                                                                    return -1;
                                                                }
                                                                return -1;
                                                            }
                                                            return -1;
                                                        }
                                                        return -1;
                                                    }
                                                    return -1;
                                                }
                                                return -1;
                                            }
                                            return -1;
                                        }
                                        return -1;
                                    }
                                    return -1;
                                }
                                return -1;
                            }
                            return -1;
                        }
                        return -1;
                    }
                    return -1;
                }
                return -1;
            }
            return -1;
        }
        if ((ts4_word)(a0 & 0xffff) < 65306) {
            return (((a0 & 0xffff) - 65536) + 240);
        }
        return -1;
    }
    return -1;
}

ts4_word fn_83195A08(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word loc50[8];
    int t2;
    ts4_word t4;

    ts4l_fill_info_8319CB10((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0]);
    t2 = fn_83195278((ts4_word)a0, (ts4_word)a1);
    if ((ts4_word)t2 == 0) {
        return t2;
    }
    t4 = ts4l_is_id_165_to_167_831CC988((ts4_word)(*(unsigned short *)((char *)(ts4_word)(a0) + 0)));
    return (fn_831953E0((ts4_word)(ts4l_fn_831CC930((ts4_word)(*(unsigned short *)((char *)(ts4_word)(a0) + 0)))), (ts4_word)t4, (ts4_word)(ts4_word)&loc50[0], (ts4_word)a1, (ts4_word)t2, (ts4_word)a2));
}

void fn_831F4B28(ts4_word a0, ts4_word a1, int a2, ts4_word a3)
{
    ts4_word t211;
    ts4_word t111;
    ts4_word t1;
    ts4_word t2;
    ts4_word t3;
    ts4_word t4;
    ts4_word t5;
    ts4_word t6;
    ts4_word t8;
    ts4_word t10;
    ts4_word t11;

    (void)a1;
    (void)a2;
    t2 = *(ts4_word *)((char *)(ts4_word)(a0) + 188);
    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 184);
    t5 = *(ts4_word *)((char *)(ts4_word)(t1) + 24);
    t3 = *(ts4_word *)((char *)(ts4_word)(t1) + 0);
    t4 = *(ts4_word *)(28 + (char *)(ts4_word)(t1));
    if ((ts4_word)t2 != (ts4_word)(t5 + (t4 + t3))) {
        return;
    }
    *(ts4_word *)((char *)(ts4_word)(a0) + 188) = (ts4_word)(t3 + t5);
    t6 = *(ts4_word *)(192 + (char *)(ts4_word)(a0));
    if ((ts4_word)t6 != 0 && (ts4_word)t6 != 255) {
        *(ts4_word *)((char *)(ts4_word)(a0) + 192) = (ts4_word)(t6 + -1);
    }
    t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 264);
    if (0 == (ts4_word)t8) {
        return;
    }
    t10 = *(ts4_word *)((char *)(ts4_word)(t1) + 8);
    t211 = ((*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)(t8) + 0))) + 36)));
    t111 = t211;
    t11 = *(ts4_word *)((char *)(ts4_word)(t1) + 4);
    ((void (*)(ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word, ts4_word))(t111))((ts4_word)t8, (ts4_word)t11, (ts4_word)t10, (ts4_word)a3, (ts4_word)t2, (ts4_word)((t4 + t3) + t5), (ts4_word)(t3 + t5));
    return;
}
