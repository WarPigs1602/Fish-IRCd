/* Tests for 64-bit flag and capability bitsets. */
#include "client.h"
#include "channel.h"

DECLARE_FLAGSET(TestFlags, 65);

int main(void)
{
  struct TestFlags flags = {{0}};
  struct Membership member = {0};
  capset_t capabilities = UINT64_C(1) << 63;
  chmode_t modes = MODE_FORWARD | MODE_HALFOP;

  if (sizeof(flagpage_t) != 8 || sizeof(capset_t) != 8 ||
      sizeof(chmode_t) != 8 || sizeof(chflags_t) != 8 ||
      sizeof(((struct Ban *)0)->flags) != 8 ||
      sizeof(((struct ListingArgs *)0)->flags) != 8 ||
      sizeof(((struct ModeBuf *)0)->mb_dest) != 8 ||
      FLAGSET_NBITS != 64 || capabilities != (UINT64_C(1) << 63) ||
      !(modes & MODE_FORWARD) || !(modes & MODE_HALFOP))
    return 1;

  member.status = UINT64_C(1) << 63;
  if (member.status != (UINT64_C(1) << 63))
    return 1;

  FlagSet(&flags, 63);
  FlagSet(&flags, 64);
  if (!FlagHas(&flags, 63) || !FlagHas(&flags, 64))
    return 1;

  FlagClr(&flags, 63);
  if (FlagHas(&flags, 63) || !FlagHas(&flags, 64))
    return 1;

  return 0;
}
