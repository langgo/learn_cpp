fn choose<T: PartialOrd>(left: T, right: T) -> T {
    if left >= right { left } else { right }
}

fn main() {
    println!("{}", choose(9_u32, 4_u32));
    println!("{}", choose(String::from("lake"), String::from("land")));
}
