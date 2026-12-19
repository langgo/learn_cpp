#[derive(Debug)]
enum ColumnError { InsideSurrogate, PastEnd }
fn main() {
    let sample = "A😀中";
    let start = byte_at_column(sample, 1).unwrap();
    let end = byte_at_column(sample, 3).unwrap();
    println!("slice={:?}", &sample[start..end]);
    println!("inside={:?}", byte_at_column(sample, 2));
    println!("past={:?}", byte_at_column(sample, 5));
}
fn byte_at_column(text: &str, wanted: usize) -> Result<usize, ColumnError> {
    let mut column = 0;
    for (byte, scalar) in text.char_indices() {
        if wanted == column {
            return Ok(byte);
        }
        column += scalar.len_utf16();
        if wanted < column {
            return Err(ColumnError::InsideSurrogate);
        }
    }
    if wanted == column {
        Ok(text.len())
    } else {
        Err(ColumnError::PastEnd)
    }
}
