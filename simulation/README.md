# What does “the best speed” buy you?

I used an offline combat model for *Honkai: Star Rail* to compare builds under a fixed time budget. An earlier question involved moving targets. For this experiment I asked specifically about five stationary targets and when to advance an ally's next turn.

The model ran for 300 action-value units against five level-95 targets. The other characters' builds, equipment budget and turn-advance policy were fixed. The search evaluated 7,363 candidates across 637 distinct speed values for Sunny (晴歌). Several equipment combinations could yield the same speed.

| Speed | Modelled total damage |
| ---: | ---: |
| 177.932 | 2,839,129,625 |
| 171.932 | 2,838,527,963 |

The runner-up was only about 0.021% below the winner. That is useful when deciding whether an exact stat target deserves special attention. It describes the best tested equipment at each speed. Speed and other equipment stats can change together. These are offline model results under the stated assumptions.

The [CSV](best-by-speed.csv) exports the highest-scoring candidate at each speed from the saved run. Run `python rank.py` to sort all 637 rows and calculate the gap. It takes only the standard library. The original simulator search is a separate, larger experiment.
