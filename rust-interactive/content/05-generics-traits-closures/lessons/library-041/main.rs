fn main() {
    let text = String::from("receipt");
    let take = || text;
    let owned = take();
    println!("owned={owned}");
}
