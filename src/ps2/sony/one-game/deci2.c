/* deci2: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: iop-gcc2.8.1 -O2 -G0 -g
int
sceDeci2ExWakeupThread(int s, int thid)
{
	struct deci2_socket *sock;
	struct deci2_socket *dbg_sock;

	sock = &d2m.sock[s];

	if (!func_00002A0C(s)) {
		return DECI2_ERR_INVALSOCK;
	}

	if (sock->unk14 == 1 && sock->unk18 == thid) {
		sock->unk1C++;
	} else {
		if (sock->unk14) {
			return DECI2_ERR_INVALID;
		}

		sock->unk14 = 1;
		sock->unk18 = thid;
		sock->unk1C = 1;
	}

	if (d2m.isdbgp_sock) {
		d2m.unk4 |= 2;
		(&d2m.sock[d2m.isdbgp_sock])->handler(10, 0, (&d2m.sock[d2m.isdbgp_sock])->opt);
	}

	return 1;
}
