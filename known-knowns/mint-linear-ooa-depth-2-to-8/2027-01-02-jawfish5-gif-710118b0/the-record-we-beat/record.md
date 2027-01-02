# The record we beat

MinT, the database of optimal net, code, OA and OOA parameters (Schurer and Schmid, University of Salzburg). Database footer: "Last update to the database: 2024-09-05".

## Query pages
| depth | URL | fetched (UTC) | HTTP | bytes | sha256 | constructive linear t | linear lower bound on t |
|---|---|---|---|---|---|---|---|
| T=2 | http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=2 | 2027-01-02T15:50:48Z | 200 | 8619 | 9bd365ce263861bfe5ea9a93f9ce318bd2254fa98cf98dfa8439bf279932dc50 | 2 | 1 |
| T=3 | http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=3 | 2027-01-02T15:50:51Z | 200 | 9517 | 9f15f638443d5f87180a04c9c3a30312f16fd7fdaa9d828e49ee87965c215ce5 | 2 | 1 |
| T=4 | http://mint.sbg.ac.at/query.php?i=x&b=3&s=8&m=6&p=smt&de=4 | 2027-01-02T15:07:02Z | 200 | 9518 | 8f0f3876e4195ac874d2e779c62d9cb1b5ac16e502dc5fbbd911e1bdbae9477f | 2 | 1 |

The pages themselves are not included in this package. HTTP status codes and response headers were not saved with these cached pages.

## Overview tables
| depth | URL | sha256 | cell (m=6, s=8) |
|---|---|---|---|
| T=2 | http://mint.sbg.ac.at/table.php?i=x&b=3&col=1&mode=cd&opt=bd&de=2&p=smt&minx=1&maxx=30&miny=0&maxy=20 | 8fd898accb3da80154cbfb7aef9d65bfe4eaacbde68f0a35cad1b129dc5c5cd0 | 2-1 |
| T=3 | http://mint.sbg.ac.at/table.php?i=x&b=3&col=1&mode=cd&opt=bd&de=3&p=smt&minx=1&maxx=30&miny=0&maxy=20 | d49477774a2e1463c149454b8ec186e5c67798c7cf8ec64e8bac79c10144afcf | 2-1 |
| T=4 | http://mint.sbg.ac.at/table.php?i=x&b=3&col=1&mode=cd&opt=bd&de=4&p=smt&minx=1&maxx=30&miny=0&maxy=20 | d02746409d0c6e53aa208474bb549d2f05dc6d60589d89179238a7006e3012eb | 2-1 |

The pages themselves are not included. The depth-2 and depth-3 tables were fetched at 2027-01-02T15:50:54Z and 2027-01-02T15:50:57Z; the depth-4 table at 2027-01-02T15:04:37Z.

## Packaging-time re-fetch
A re-fetch of the depth-2 query page at 2027-01-02T18:00:19Z timed out with no response (curl exit 28). Earlier packaging-time attempts between 2027-01-02T17:42Z and 2027-01-02T17:57Z also failed. The record above is the snapshot saved on the morning of 2027-01-02.

## What this package changes
At each of the three cells, the linear lower bound on t rises from 1 to 2, meeting the constructive linear t = 2, so t = 2 is exact.
