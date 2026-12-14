(defun add_to_table (num table)
	(multiple-value-bind (value present) (gethash num table)
		(if present
			(setf (gethash num table) (+ value 1))
			(setf (gethash num table) 1))))

(defun read_input (table)
	(format t "Enter input file location: ")
	(finish-output)
	(let ((filename (read-line))) 
		(let ((stream (open filename :direction :input)) (line nil))
			(loop 
				do (setf line (read-line stream nil nil))
				while line
				do (add_to_table (parse-integer line) table))
			(close stream))))

(defun adjust_max (key value table top_3_vec)
	(if (or (null (aref top_3_vec 2)) (> value (gethash (aref top_3_vec 2) table)))
		(setf (aref top_3_vec 2) key)
		(return-from adjust_max))

	(if (or (null (aref top_3_vec 1)) (> value (gethash (aref top_3_vec 1) table)))
		(rotatef (aref top_3_vec 1) (aref top_3_vec 2))
		(return-from adjust_max))

	(if (or (null (aref top_3_vec 0)) (> value (gethash (aref top_3_vec 0) table)))
		(rotatef (aref top_3_vec 0) (aref top_3_vec 1))
		(return-from adjust_max)))


(defun compute_max (table)
	(let ((top_3 (vector nil nil nil)))
		(maphash #'(lambda (key value)
			(adjust_max key value table top_3))
			table)
		top_3))

(defun main ()
	(let ((table (make-hash-table)))
		(read_input table)
		(format t "~a~%" (reduce #'* (compute_max table)))))

