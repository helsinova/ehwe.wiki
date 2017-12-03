Remap this in ``~/.gitconfig`` to fit the server hosting the submodules for
example like this (typical Gerrit hosting):

```
[url "ssh://account@server:29418/pathname/"]
    insteadOf = ssh://siterepo/

[url "ssh://account@review_server:29418/pathname/"]
    pushInsteadOf = ssh://siterepo/
    pushInsteadOf = ssh://account@server:29418/pathname/
```

If no review server is used, only the first remap is needed.
