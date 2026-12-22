"""Verify the transitions from K17 through P13 to the smaller tasks."""

from collections import Counter

from openings16 import check
from path16 import reductions

if __name__ == "__main__":
    paths = reductions(13)
    check(
        paths
        == Counter(
            H23=21600,
            H02=5508,
            H12=5400,
            F=3840,
            R=3840,
            D=3360,
            C=3000,
            S=2904,
            P=864,
            Q=846,
            H01=612,
            P9=588,
        )
    )
    print(
        "P13 paths to intermediate games",
        sum(paths.values()),
        dict(sorted(paths.items())),
    )
