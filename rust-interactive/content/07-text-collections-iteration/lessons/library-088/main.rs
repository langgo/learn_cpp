fn main() {
    let mut queue = vec![String::from("a"), String::from("b"), String::from("c")];
    let mut pulled = queue.drain(..2);
    let first = pulled.next().unwrap();
    drop(pulled);
    queue.push(String::from("d"));
    println!("first={first}; queue={queue:?}");

    let mut words = vec!["a", "b", "c", "d"];
    let mut replaced = words.splice(1..3, ["x", "y", "z"]);
    println!("first replaced={:?}", replaced.next());
    drop(replaced);
    println!("after={words:?}");
    drop(words.splice(2..2, ["!"]));
    println!("inserted={words:?}");
}
