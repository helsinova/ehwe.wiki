```
[url "ssh://account@server:29418/pathname/"]
    insteadOf = ssh://siterepo/

[url "ssh://account@review_server:29418/pathname/"]
    pushInsteadOf = ssh://siterepo/
    pushInsteadOf = ssh://account@server:29418/pathname/
```