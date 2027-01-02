# The record we beat

The MinT snapshot was a cached scrape from Jan 2, 2027, 08:50 MT (2027-01-02T15:50Z), because the live site was unreachable. The depth-2 target query page was saved at 08:50:49 MT, and the depth-2 and depth-3 overview tables at 08:51 MT. An earlier depth-3 query page, saved at 08:07 MT, agrees with the depth-3 overview table.
Fetch times below are the saved files' timestamps. HTTP status codes and response headers were not saved with these cached pages. The pages themselves are not included in this package. The MinT database footer reads "Last update to the database: 2024-09-05".

| snapshot | URL | saved (UTC) | bytes | sha256 of page |
|---|---|---|---|---|
| query page, T=2, s=11 | http://mint.sbg.ac.at/query.php?i=x&b=4&s=11&m=5&p=smt&de=2 | 2027-01-02T15:50:49Z | 9399 | 1dcb00b607f0c255381a5c4285a7ad157a76b913f4e985a196f82b596671fe53 |
| overview table, T=2 | http://mint.sbg.ac.at/table.php?i=x&b=4&col=1&mode=cd&opt=bd&de=2&p=smt&minx=1&maxx=30&miny=0&maxy=20 | 2027-01-02T15:51:01Z | 69809 | 6f0c542546d675f20be6d01fcb8460717e01b1c6ef74915d25d69840d941218e |
| overview table, T=3 | http://mint.sbg.ac.at/table.php?i=x&b=4&col=1&mode=cd&opt=bd&de=3&p=smt&minx=1&maxx=30&miny=0&maxy=20 | 2027-01-02T15:51:02Z | 72355 | 315d776d1e712543ffcf998c61578431ec62676d31285fdc553cc4c754868a66 |
| query page, T=3, s=11 | http://mint.sbg.ac.at/query.php?i=x&b=4&s=11&m=5&p=smt&de=3 | 2027-01-02T15:07:00Z | 9735 | 2dd4745279b798809f9235a441a976bdb3da013465d5650cd5263ac691c1e38e |

## Extracted cells
- (b=4, T=2, m=5, s=11): constructive and linear t = 2, strength k = 3; lower bound t >= 1, because there is no OOA of strength 5 by the linear programming bound.
- (b=4, T=3, m=5, s=11): constructive and linear t = 2, strength k = 3; lower bound t >= 1.

Neighboring values at b=4, m=5, extracted from the two overview tables:

| s | T=2: MinT t | T=3: MinT t |
|---|---|---|
| 3 | exact 0 | exact 0 |
| 4 | exact 0 | exact 0 |
| 5 | exact 0 | exact 0 |
| 6 | exact 1 | exact 1 |
| 7 | exact 1 | exact 1 |
| 8 | exact 1 | exact 1 |
| 9 | exact 1 | exact 1 |
| 10 | exact 1 | exact 1 |
| 11 | constructive linear 2; lower bound 1 | constructive linear 2; lower bound 1 |
| 12 | exact 2 | exact 2 |
| 13 | exact 2 | exact 2 |
| 14 | exact 2 | exact 2 |
| 15 | exact 2 | exact 2 |

## Packaging-time re-fetch
A re-fetch of the depth-2 target query page at 2027-01-02T18:02:23Z timed out with no response (curl exit 28). Earlier attempts later on the same morning also timed out or returned an empty reply.

## What this package changes
At (b=4, m=5, s=11), for T=2 and T=3, the linear lower bound on t rises from 1 to 2, meeting the constructive linear t = 2. Thus linear t = 2 is exact.
