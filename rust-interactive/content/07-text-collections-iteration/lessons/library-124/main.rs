fn main() {
    let line = "host=localhost=8080";
    println!("first={:?}", line.split_once('='));
    println!("last={:?}", line.rsplit_once('='));
    println!("missing={:?}", "host".rsplit_once('='));
    println!("empty={:?}", "abc".rsplit_once(""));
}
