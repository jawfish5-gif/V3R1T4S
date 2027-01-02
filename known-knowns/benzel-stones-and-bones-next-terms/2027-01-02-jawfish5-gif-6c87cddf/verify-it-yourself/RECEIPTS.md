# Receipts

Actual output of sh verify-it-yourself/run_checks.sh, run before packaging on 2027-01-02.

```text
SHA256SUMS: OK
A364416: both programs reproduce 17 of 18 published terms
  mod 16: 3:1, 4:10, 5:4, 6:4, 7:4, 8:4, 9:4, 10:12, 11:4, 12:12, 13:4, 14:4, 15:4, 16:4, 17:4, 18:12, 19:4, 20:12
A364417: both programs reproduce 16 of 17 published terms
  mod 16: 3:3, 4:2, 5:14, 6:2, 7:14, 8:10, 9:6, 10:10, 11:6, 12:2, 13:14, 14:2, 15:14, 16:10, 17:6, 18:10, 19:6
A364418: both programs reproduce 15 of 15 published terms
  mod 16: 3:3, 4:6, 5:4, 6:4, 7:12, 8:12, 9:4, 10:12, 11:12, 12:4, 13:4, 14:4, 15:12, 16:12, 17:4
A364438: both programs reproduce 15 of 15 published terms
  mod 16: 3:9, 4:14, 5:6, 6:10, 7:2, 8:6, 9:14, 10:2, 11:10, 12:14, 13:6, 14:10, 15:2, 16:6, 17:14
not reproduced because of memory limits: A364416(20), A364417(19)
A364418(18) = 293386208657897976437408350505472187184430540255673411771426017490479990060: A=B, mod 16 = 12 (expected 12)
A364438(18) = 865754551936830269541157542428611867049743092895660923070794028370837273010: A=B, mod 16 = 2 (expected 2)
A364418(19) = 177572869191375382819313571661780797867233809828512815591490055411099478000393840220: A=B, mod 16 = 12 (expected 12)
modular validation: 20 runs match
saved evidence and index: OK
exact cover (3,2): A364416=1 A364418=3 OK
exact cover (3,3): A364417=3 A364438=9 OK
exact cover (4,4): A364416=10 A364418=102 OK
exact cover (4,5): A364417=18 A364438=270 OK
exact cover (5,6): A364416=84 A364418=10260 OK
exact cover (5,7): A364417=142 A364438=27110 OK
fresh C++ reruns n=3..10: 32 runs OK
PASS
```
