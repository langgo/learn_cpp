fn main() {
    let mut slots = [0, 0];
    let mut index = 0usize;
    let before = slots[index];
    slots[index] = {
        index = 1;
        9
    };
    println!("before={before} slots={slots:?} index={index}");
}
