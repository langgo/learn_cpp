fn main() {
    for (left, right) in [(None, None), (Some("a"), None),
                         (None, Some("b")), (Some("a"), Some("a"))] {
        println!("left={left:?} right={right:?} selected={:?}", left.xor(right));
    }
}
