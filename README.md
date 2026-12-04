# Hesll's compilation of (implemented) Solutions

## Naming convention

### ICPC

#### Terminology
1. `level`: the tier of the competition. In this repository, `level` belong to one of the followings:
  - `provincial`
  - `national`
  - `regional`
  - `champ`
  - `wf`
2. `year`: the last two digits of the year that the regional was organised in. Note that the year is based on the official name that the regional's organising committee set, and not based on the season (thus two regional of the same season X-(X+1) could be in two different year X or X+1).
3. `champ-region`: the short-hand of each super-region's Championships. Currently, there are: Asia-Pacific `apac`, Europe `euc`, Asia East Continent `aecf`, Northern Eurasia `nef`, and North America `nac`.
4. `reg-site`: the name of the Regional site in that `year`. Note that it's based on the city, not the country.

Note:
- Provincials are the pre-season friendly competitions that ICPC Vietnam organises before the National, hosted by three universities represents Northern-Central-Southern Viet Nam.
- To follow my own convention, the national preliminary contest of other countries' regional is `national`.

#### Rules
For competitions from Regional upwards, and Vietnamese's National and Provincial, the format is `[level][year]_[info]`, with `year` as the last two digits of the year organised, and `info` depends on `level`:
- `national` and `wf`: none
- `provincial`: `north` or `central` or `south`
- `regional`: `[champ-region]_[reg-site]`
- `champ`: `[champ-region]`

For other countries' so-called `national`, the rule is `national_[country][year]`, with `country` as the country that hosted the regional that year.

#### Example

- `provincial25_south`: The 2025 ICPC Vietnam Southern Provincial contest
- `national26`: The 2026 ICPC Vietnam National contest
- `national_indonesia25`: INC 2025
- `regional25_nef_nw-russia`: The 2025 ICPC Northwestern Russia Regional contest
- `champ24_aecf`: The 2024 ICPC Asia East Continent Final contest
- `wf24`: The 2024 ICPC World Finals
