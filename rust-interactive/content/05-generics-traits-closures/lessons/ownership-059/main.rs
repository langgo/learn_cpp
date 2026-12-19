fn choose<'a>(x: &'a String, y: &'a String) -> &'a String {
    if x.len() >= y.len() { x } else { y }
}

fn main() {
    let long = String::from("long text");
    let result;
    {
        let short = String::from("x");
        result = choose(&long, &short);
        println!("inside={}", result);
    }
    println!("owner={}", long);
}
