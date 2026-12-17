from tools.src.eboot.patch_eboot import patch_eboot
from tools.src.lt.patch_lt import patch_lt
from tools.src.movie.credits_movie import build_credits_movie
from tools.src.movie.rules_movie import build_rules_movie
from tools.src.pr.calcOffsetTable import patch_pr
from tools.src.replace_iso import replace_iso
from tools.src.sc.sc_encode import sc_encode
from tools.src.sc.sc_pack import sc_pack
from tools.src.union.union_cgs_insert import cgs_insert
from tools.src.union.union_pack import union_pack
from tools.src.xdelta import build_xdelta


def main():
    patch_eboot()
    patch_lt()
    patch_pr()
    sc_encode()
    sc_pack()
    cgs_insert()
    union_pack()
    build_rules_movie()
    build_credits_movie()
    replace_iso()
    build_xdelta()


if __name__ == "__main__":
    main()
