fn main() {
    let mut target = vec![String::from("A")];
    let mut source = vec![String::from("B"), String::from("C")];
    target.append(&mut source);
    println!("target={target:?}, source={source:?}");
    source.push(String::from("D"));
    println!("reused={source:?}");
}
