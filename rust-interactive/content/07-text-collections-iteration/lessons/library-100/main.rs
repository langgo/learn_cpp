fn main() {
    let labels = [String::from("red"), String::from("blue")];
    let lengths = labels.each_ref().map(|text| text.len());
    println!("lengths={lengths:?} labels={labels:?}");
    let empty: [String; 0] = [];
    let empty_lengths = empty.each_ref().map(|text| text.len());
    println!("empty={empty_lengths:?}");
}
