fn main() {
    let separator = "";
    for label in ["中A", ""] {
        println!("input={label:?} scalars={}", label.chars().count());
        for field in label.split(separator) {
            println!("field=[{field}]");
        }
    }
}
