fn main() {
    let bytes = b"abc";
    for index in [0, 3, 4] {
        match bytes.split_at_checked(index) {
            Some((left, right)) => println!("{index}: left={left:?} right={right:?}"),
            None => println!("{index}: none"),
        }
    }
}
