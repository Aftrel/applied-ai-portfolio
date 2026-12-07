# Does a second coding model pay for itself?

I wanted to know whether a stronger coding model could save both time and allowance by handing suitable tasks to a cheaper one. After an initial trial, I requested a longer task that gave the collaboration approach a fair opportunity. The second comparison used an 11-module project with reconciliation, batch replay, atomic storage and an audit chain.

| Measure | Codex alone | Codex with DeepSeek |
| --- | ---: | ---: |
| Total execution time | 14 min 49 s | 16 min 04 s |
| Fixed checks passed | 242 / 242 | 242 / 242 |
| Modules from DeepSeek used in the result | 0 | 7 |
| Codex weighted token-use index | 100 | 140.6 |

Delegation worked in the narrow sense that all seven modules were used. The combined run still took 75 seconds longer, about 8.4%. Reading context and reviewing handoffs also consumed resources. I discontinued this setup for my own workflow.

### How much confidence should a reader place in that conclusion?

The fixed checks measured acceptance on this task. There was one comparison, so model variability, run order and task choice could all matter. The token-use index is a weighted estimate for Codex. It does not measure the account's actual allowance or the combined monetary cost of both models.

The table was transcribed from the retained project conversation after the detailed run logs and test workspaces were cleared. The [summary data](runs.csv) and [calculator](compare.py) reproduce the arithmetic. To try it, run `python compare.py` in this directory.
