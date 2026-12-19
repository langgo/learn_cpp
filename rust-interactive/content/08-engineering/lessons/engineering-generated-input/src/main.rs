const TEXT: &str = include_str!("message.txt");
include!(concat!(env!("OUT_DIR"), "/price.rs"));

fn main() {
    print!("{TEXT}");
    println!("price={PRICE}");
}
