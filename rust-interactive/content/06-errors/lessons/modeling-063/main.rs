fn main() {
    let inputs = [(None, None), (Some(2_u16), None), (None, Some(9)), (Some(2), Some(9))];
    for (start, end) in inputs {
        let paired = start.zip(end);
        println!("input=({start:?}, {end:?}) paired={paired:?} restored={:?}", paired.unzip());
    }
}
