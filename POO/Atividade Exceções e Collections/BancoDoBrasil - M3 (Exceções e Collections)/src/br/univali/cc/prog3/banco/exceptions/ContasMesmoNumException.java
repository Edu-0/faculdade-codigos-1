/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Exception.java to edit this template
 */
package br.univali.cc.prog3.banco.exceptions;

/**
 *
 * @author eduar
 */
public class ContasMesmoNumException extends Exception {

    /**
     * Creates a new instance of <code>ContasMesmoBNException</code> without
     * detail message.
     */
    public ContasMesmoNumException() {
    }

    /**
     * Constructs an instance of <code>ContasMesmoBNException</code> with the
     * specified detail message.
     *
     * @param msg the detail message.
     */
    public ContasMesmoNumException(String msg) {
        super(msg);
    }
}
