fn main() {
    let text = ",a,,";
    println!("split:");
    for part in text.split(',') {
        println!("[{part}]");
    }
    println!("terminator:");
    for part in text.split_terminator(',') {
        println!("[{part}]");
    }

}
