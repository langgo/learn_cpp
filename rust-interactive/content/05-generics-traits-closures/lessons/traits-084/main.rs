#[derive(PartialEq)]
struct Item { id: u32, label: String }
fn main() {
    let first = Item { id: 7, label: String::from("draft") };
    let second = Item { id: 7, label: String::from("done") };
    println!("same_id={} equal={}", first.id == second.id, first == second);
}
