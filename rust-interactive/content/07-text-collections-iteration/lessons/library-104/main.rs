fn main() {
    let text = "west:queue:ok";
    let count = 2;
    let mut right = text.rsplitn(count, ':');
    println!("right={:?}|{:?} rest={:?}", right.next(), right.next(), right.next());
    let mut left = text.splitn(count, ':');
    println!("left={:?}|{:?} rest={:?}", left.next(), left.next(), left.next());
}
