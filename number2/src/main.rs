use std::io::{self, Write};

fn main() {

    let (row1, col1) = input_matrix_size();
    let (row2, col2) = input_matrix_size();

    if row1 != row2 || col1 != col2 {
        println!("오류: 두 행렬의 크기가 다르면 더할 수 없습니다.");
        return;
    }

    println!("--- 첫 번째 행렬 입력 ---");
    let matrix1 = input_matrix_data(row1, col1);

    println!("--- 두 번째 행렬 입력 ---");
    let matrix2 = input_matrix_data(row2, col2);

    let result_matrix = add_matrix(&matrix1, &matrix2);

    println!("=== 덧셈 결과 ===");
    for row in result_matrix {
        println!("{:?}", row);
    }
}

// [수정됨] String을 반환하던 오류 해결 -> usize 반환
fn input_matrix_size() -> (usize, usize) {
    println!("행(Row) 개수 입력:");
    let mut r_str = String::new();
    io::stdin().read_line(&mut r_str).expect("입력 실패");
    let r: usize = r_str.trim().parse().expect("숫자를 입력해야 합니다");

    println!("열(Col) 개수 입력:");
    let mut c_str = String::new();
    io::stdin().read_line(&mut c_str).expect("입력 실패");
    let c: usize = c_str.trim().parse().expect("숫자를 입력해야 합니다");

    return (r, c);
}

fn input_matrix_data(rows: usize, cols: usize) -> Vec<Vec<i32>> {
    let mut matrix = Vec::new();

    for r in 0..rows {
        let mut row_vec = Vec::new();
        println!("{}번째 행의 데이터를 입력하세요 ({}개):", r + 1, cols);
        
        for _c in 0..cols {
            print!("값 입력: ");
            io::stdout().flush().unwrap();

            let mut input = String::new();
            io::stdin().read_line(&mut input).unwrap();
            
            // [수정됨] Result 타입을 i32로 변환 (.expect 추가)
            let val: i32 = input.trim().parse().expect("정수를 입력하세요");
            row_vec.push(val);
        }
        matrix.push(row_vec);
    }
    matrix
}

fn add_matrix(m1: &Vec<Vec<i32>>, m2: &Vec<Vec<i32>>) -> Vec<Vec<i32>> {
    let rows = m1.len();
    let cols = m1[0].len();
    let mut result = Vec::new();

    for r in 0..rows {
        let mut row_vec = Vec::new();
        for c in 0..cols {
            let sum = m1[r][c] + m2[r][c];
            row_vec.push(sum);
        }
        result.push(row_vec);
    }
    
    return result;
}