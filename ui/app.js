let users = {};
let friends = {};

// MESSAGE
function showMsg(text) {
    msg.innerText = text;
}

// ADD USER
function addUser() {
    let id = userId.value;
    let name = userName.value;

    if (!id || !name) return showMsg("Enter valid details");

    if (users[id]) return showMsg("User already exists");

    users[id] = { name };
    friends[id] = [];

    showMsg("User added successfully ✅");
}

// ADD FRIEND
function addFriend() {
    let u = f1.value;
    let v = f2.value;

    if (!users[u] || !users[v] || u === v)
        return showMsg("Invalid users");

    if (!friends[u].includes(v)) {
        friends[u].push(v);
        friends[v].push(u);
    }

    showMsg("Friend added 🤝");
}

// SEARCH
function searchUser() {
    let name = searchName.value;
    let out = "";

    for (let u in users) {
        if (users[u].name.includes(name)) {
            out += users[u].name + "\n";
        }
    }

    searchOutput.innerText = out || "No results";
}

// POPULAR
function showPopular() {
    let arr = [];

    for (let u in friends) {
        arr.push([friends[u].length, u]);
    }

    arr.sort((a,b)=>b[0]-a[0]);

    let out = "";
    arr.slice(0,5).forEach(x=>{
        out += users[x[1]].name + " ("+x[0]+")\n";
    });

    popularOutput.innerText = out;
}

// MUTUAL
function mutualFriends() {
    let u1 = m1.value, u2 = m2.value;
    let out = "";

    for (let f of friends[u1]||[]) {
        if ((friends[u2]||[]).includes(f)) {
            out += users[f].name + "\n";
        }
    }

    mutualOutput.innerText = out || "None";
}

// SUGGESTIONS
function suggest() {
    let id = sid.value;
    let score = {};

    for (let f of friends[id]||[]) {
        for (let ff of friends[f]||[]) {
            if (ff===id || (friends[id]||[]).includes(ff)) continue;
            score[ff]=(score[ff]||0)+1;
        }
    }

    let out="";
    for (let k in score) {
        out+=users[k].name+" ("+score[k]+")\n";
    }

    suggestOutput.innerText = out || "No suggestions";
}

// BFS
function runBFS() {
    let start = startId.value;
    let vis=new Set(), q=[start], out="";

    vis.add(start);

    while(q.length){
        let n=q.shift();
        out+=users[n].name+" -> ";

        for(let x of friends[n]){
            if(!vis.has(x)){
                vis.add(x);
                q.push(x);
            }
        }
    }

    graphOutput.innerText=out;
}

// DFS
function runDFS() {
    let start = startId.value;
    let vis=new Set(), out="";

    function dfs(n){
        vis.add(n);
        out+=users[n].name+" -> ";
        for(let x of friends[n]){
            if(!vis.has(x)) dfs(x);
        }
    }

    dfs(start);
    graphOutput.innerText=out;
}

// SHORTEST PATH
function shortestPath() {
    let s=src.value,d=dest.value;
    let q=[s],vis=new Set([s]),par={};
    par[s]=null;

    while(q.length){
        let n=q.shift();
        if(n===d) break;

        for(let x of friends[n]){
            if(!vis.has(x)){
                vis.add(x);
                par[x]=n;
                q.push(x);
            }
        }
    }

    let path=[],cur=d;
    while(cur){
        path.push(users[cur].name);
        cur=par[cur];
    }

    path.reverse();
    pathOutput.innerText=path.join(" -> ");
}

// GROUPS
function groups() {
    let vis=new Set(), out="";

    for(let u in users){
        if(!vis.has(u)){
            let q=[u];
            vis.add(u);

            while(q.length){
                let n=q.shift();
                out+=users[n].name+" ";

                for(let x of friends[n]){
                    if(!vis.has(x)){
                        vis.add(x);
                        q.push(x);
                    }
                }
            }
            out+="\n";
        }
    }

    groupOutput.innerText=out;
}

// CYCLE
function checkCycle() {
    let vis=new Set();

    function dfs(n,p){
        vis.add(n);

        for(let x of friends[n]){
            if(!vis.has(x)){
                if(dfs(x,n)) return true;
            }
            else if(x!==p) return true;
        }
        return false;
    }

    for(let u in users){
        if(!vis.has(u)){
            if(dfs(u,null)){
                cycleOutput.innerText="Cycle detected";
                return;
            }
        }
    }

    cycleOutput.innerText="No cycle";
}

// SAVE FILE
function saveData() {
    let text = "";

    for (let id in users) {
        text += id + " " + users[id].name + "\n";
    }

    text += "#\n";

    for (let u in friends) {
        for (let v of friends[u]) {
            text += u + " " + v + "\n";
        }
    }

    let blob = new Blob([text], { type: "text/plain" });
    let a = document.createElement("a");

    a.href = URL.createObjectURL(blob);
    a.download = "data.txt";
    a.click();

    showMsg("File downloaded 📁");
}